// Browser playback uses the same GPL-licensed PCM loops as the firmware.
class ChanterPreview {
  async loadSamples() {
    this.loading ??= fetch(new URL("preview-samples.json", document.baseURI))
      .then(response => {
        if (!response.ok) throw new Error("Could not load the sample banks.");
        return response.json();
      }).then(samples => { this.samples = samples; }).catch(error => {
        this.loading = undefined;
        throw error;
      });
    await this.loading;
  }

  async start() {
    this.context ??= new AudioContext();
    await Promise.all([this.context.resume(), this.loadSamples()]);
  }

  stopVoice(voice) {
    if (!voice) return;
    const time = this.context.currentTime;
    voice.gain.gain.cancelAndHoldAtTime(time);
    voice.gain.gain.linearRampToValueAtTime(0, time + 0.012);
    voice.source.stop(time + 0.013);
  }

  playVoice(pcm, note, gain) {
    const context = this.context;
    const buffer = context.createBuffer(1, pcm.length, this.samples.sampleRate);
    buffer.copyToChannel(Float32Array.from(pcm, value => value / 32768), 0);
    const source = context.createBufferSource();
    source.buffer = buffer;
    source.loop = true;
    const frequency = 440 * 2 ** ((note - 69) / 12);
    source.playbackRate.value = frequency * pcm.length / this.samples.sampleRate;
    const volume = context.createGain();
    volume.gain.setValueAtTime(0, context.currentTime);
    volume.gain.linearRampToValueAtTime(gain, context.currentTime + 0.008);
    source.connect(volume).connect(context.destination);
    source.start();
    return {source, gain: volume};
  }

  update(enabled, bankId, note, droneNote, touchOn) {
    const bank = this.samples?.banks[bankId - 3];
    const playing = enabled && bank && note !== null;
    const noteKey = playing ? bankId + ":" + note : "";
    const dronePlaying = enabled && bank && (touchOn ?? playing);
    const droneKey = dronePlaying ? bankId + ":" + droneNote : "";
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
    if (droneKey !== this.droneKey) {
      this.stopVoice(this.drone);
      this.drone = dronePlaying ? this.playVoice(bank.drone, droneNote, 0.085) : null;
      this.droneKey = droneKey;
    }
  }
}
