// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
// Browser playback uses the same GPL-licensed PCM loops as the firmware.
class ChanterPreview {
  estimatePitch(buffer) {
    const channel = buffer.getChannelData(0);
    const step = Math.max(1, Math.floor(buffer.sampleRate / 11025));
    const sampleRate = buffer.sampleRate / step;
    const start = Math.floor(buffer.sampleRate * 0.6);
    const size = Math.floor(sampleRate * 0.12);
    const maxLag = Math.floor(sampleRate / 90);
    if (start + (size + maxLag) * step >= channel.length) throw new Error(tr("Sample is too short."));
    const values = Array.from({length: size + maxLag}, (_, i) => channel[start + i * step]);
    const mean = values.reduce((sum, value) => sum + value, 0) / values.length;
    for (let i = 0; i < values.length; i++) values[i] -= mean;
    const scores = [];
    for (let lag = Math.floor(sampleRate / 2000); lag <= maxLag; lag++) {
      let sum = 0, left = 0, right = 0;
      for (let i = 0; i < size; i++) {
        const a = values[i], b = values[i + lag];
        sum += a * b; left += a * a; right += b * b;
      }
      scores[lag] = left > 1e-8 && right > 1e-8 ? sum / Math.sqrt(left * right) : 0;
    }
    const peaks = [];
    for (let lag = Math.floor(sampleRate / 2000) + 1; lag < maxLag; lag++) {
      if (scores[lag] > scores[lag - 1] && scores[lag] >= scores[lag + 1]) peaks.push(lag);
    }
    const best = Math.max(0, ...peaks.map(lag => scores[lag]));
    const lag = peaks.find(candidate => scores[candidate] >= Math.max(0.8, best * 0.94));
    if (!lag) throw new Error(tr("Could not estimate the sample pitch."));
    const before = scores[lag - 1], after = scores[lag + 1];
    const denominator = before - 2 * scores[lag] + after;
    const correction = denominator ? 0.5 * (before - after) / denominator : 0;
    return sampleRate / (lag + correction);
  }

  async decodeTraverso(files) {
    const expected = ["bb2(ish).wav", "c3(ish).wav", "db(ish).wav",
      "eb(ish).wav", "f(ish).wav", "f3(ish).wav"];
    const names = files.map(file => file.name.toLowerCase());
    if (names.length !== expected.length || expected.some(name => !names.includes(name))) {
      throw new Error(tr("Select the six original Traverso WAV files."));
    }
    this.context ??= new AudioContext();
    return Promise.all(files.map(async file => {
      const buffer = await this.context.decodeAudioData(await file.arrayBuffer());
      const frequency = this.estimatePitch(buffer);
      return {buffer, frequency};
    }));
  }

  setTraverso(samples) {
    this.localSamples = samples;
    this.localRevision = (this.localRevision || 0) + 1;
  }

  async loadSamples() {
    this.loading ??= fetch(new URL("preview-samples.json", document.baseURI))
      .then(response => {
        if (!response.ok) throw new Error(tr("Could not load the sample banks."));
        return response.json();
      }).then(samples => { this.samples = samples; }).catch(error => {
        this.loading = undefined;
        throw error;
      });
    await this.loading;
  }

  async start(local = false) {
    this.context ??= new AudioContext();
    await Promise.all([this.context.resume(), ...(local ? [] : [this.loadSamples()])]);
  }

  stopVoice(voice) {
    if (!voice) return;
    const time = this.context.currentTime;
    voice.gain.gain.setTargetAtTime(0, time, 0.003);
    voice.source.stop(time + 0.018);
  }

  tuneVoice(source, note) {
    const frequency = 440 * 2 ** ((note - 69) / 12);
    source.playbackRate.setValueAtTime(frequency * source.buffer.duration, this.context.currentTime);
  }

  playVoice(pcm, note, gain) {
    const context = this.context;
    const buffer = context.createBuffer(1, pcm.length, this.samples.sampleRate);
    buffer.copyToChannel(Float32Array.from(pcm, value => value / 32768), 0);
    const source = context.createBufferSource();
    source.buffer = buffer;
    source.loop = true;
    this.tuneVoice(source, note);
    const volume = context.createGain();
    volume.gain.setValueAtTime(0, context.currentTime);
    volume.gain.linearRampToValueAtTime(gain, context.currentTime + 0.008);
    source.connect(volume).connect(context.destination);
    source.start();
    return {source, gain: volume};
  }

  playTraverso(sample, note) {
    const source = this.context.createBufferSource();
    source.buffer = sample.buffer;
    source.loop = true;
    source.loopStart = Math.min(0.6, sample.buffer.duration * 0.25);
    source.loopEnd = Math.min(1.6, sample.buffer.duration * 0.75);
    source.playbackRate.setValueAtTime(440 * 2 ** ((note - 69) / 12) / sample.frequency, this.context.currentTime);
    const volume = this.context.createGain();
    volume.gain.setValueAtTime(0, this.context.currentTime);
    volume.gain.linearRampToValueAtTime(0.27, this.context.currentTime + 0.008);
    source.connect(volume).connect(this.context.destination);
    source.start();
    return {source, gain: volume};
  }

  update(enabled, bankId, note, droneNote, touchOn, droneLevel = 35) {
    const local = bankId === "traverso";
    if (local) {
      const playing = enabled && this.localSamples?.length && note !== null;
      const noteKey = playing ? `traverso:${this.localRevision}:${note}` : "";
      if (noteKey !== this.noteKey) {
        this.stopVoice(this.chanter);
        this.chanter = null;
        if (playing) {
          const frequency = 440 * 2 ** ((note - 69) / 12);
          const sample = this.localSamples.reduce((nearest, item) =>
            Math.abs(Math.log(item.frequency / frequency)) < Math.abs(Math.log(nearest.frequency / frequency)) ? item : nearest);
          this.chanter = this.playTraverso(sample, note);
        }
        this.noteKey = noteKey;
      }
      this.stopVoice(this.drone);
      this.drone = null;
      this.droneBank = null;
      return;
    }
    const bank = this.samples?.banks[bankId - 3];
    const playing = enabled && bank && note !== null;
    const noteKey = playing ? bankId + ":" + note : "";
    const dronePlaying = enabled && bank && (touchOn ?? playing);
    const droneBank = dronePlaying ? bankId : null;
    const droneGain = 0.085 * droneLevel / 35;
    if (noteKey !== this.noteKey) {
      this.stopVoice(this.chanter);
      this.chanter = null;
      if (playing) {
        const [, pcm] = bank.notes.reduce((nearest, sample) =>
          Math.abs(sample[0] - note) < Math.abs(nearest[0] - note) ? sample : nearest);
        this.chanter = this.playVoice(pcm, note, 0.27);
      }
      this.noteKey = noteKey;
    }
    if (droneBank !== this.droneBank) {
      this.stopVoice(this.drone);
      this.drone = dronePlaying ? this.playVoice(bank.drone, droneNote, droneGain) : null;
      this.droneBank = droneBank;
    } else if (this.drone) {
      if (droneNote !== this.droneNote) this.tuneVoice(this.drone.source, droneNote);
      if (droneGain !== this.droneGain) {
        this.drone.gain.gain.setTargetAtTime(droneGain, this.context.currentTime, 0.008);
      }
    }
    this.droneNote = droneNote;
    this.droneGain = droneGain;
  }
}
