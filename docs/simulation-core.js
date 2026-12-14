// Fingering and sample handling for the standalone OpenPipe simulator.
"use strict";

function simulationNote(preset, mask) {
  if (preset.usesOn && !(mask & (1 << 10))) return null;
  for (const row of preset.rows) {
    for (const encoded of row.patterns) {
      if ((mask & (encoded & 0xffff)) === ((encoded >>> 16) & 0x7fff)) {
        return row.note;
      }
    }
  }
  return null;
}

function simulationBanks(preview, traverso) {
  const names = ["Great Highland Bagpipe", "Gaita Galega", "Gaita Asturiana",
    "Uilleann Pipes", "Säckpipa"];
  const banks = names.map((name, index) => {
    const bank = preview.banks[index];
    const convert = pcm => ({pcm, rootHz: preview.sampleRate / pcm.length});
    return {name, notes: bank.notes.map(([note, pcm]) => ({note, ...convert(pcm)})),
      drone: convert(bank.drone)};
  });
  banks.push({name: "Traverso", ...traverso});
  return banks;
}

class SimulationAudio {
  constructor(sampleRate) {
    this.sampleRate = sampleRate;
    this.buffers = new WeakMap();
    this.noteVoice = null;
    this.droneVoice = null;
  }

  async start() {
    const Audio = window.AudioContext || window.webkitAudioContext;
    if (!Audio) throw new Error("This browser does not support audio playback.");
    this.context ??= new Audio();
    await this.context.resume();
    if (this.context.state !== "running") throw new Error("The browser did not enable audio.");
  }

  stopVoice(voice) {
    if (!voice) return;
    const time = this.context.currentTime;
    voice.gain.gain.cancelScheduledValues(time);
    voice.gain.gain.setTargetAtTime(0, time, 0.003);
    voice.source.stop(time + 0.025);
  }

  playVoice(sample, note, volume) {
    const context = this.context;
    let buffer = this.buffers.get(sample.pcm);
    if (!buffer) {
      buffer = context.createBuffer(1, sample.pcm.length, this.sampleRate);
      buffer.copyToChannel(Float32Array.from(sample.pcm, value => value / 32768), 0);
      this.buffers.set(sample.pcm, buffer);
    }
    const source = context.createBufferSource();
    source.buffer = buffer;
    source.loop = true;
    source.playbackRate.value = (440 * 2 ** ((note - 69) / 12)) / sample.rootHz;
    const gain = context.createGain();
    gain.gain.setValueAtTime(0, context.currentTime);
    gain.gain.linearRampToValueAtTime(volume, context.currentTime + 0.008);
    source.connect(gain).connect(context.destination);
    source.start();
    return {source, gain};
  }

  update(enabled, bank, bankIndex, note, droneNote, droneOn, master, droneLevel) {
    if (!this.context) return;
    const noteKey = enabled && note !== null ? `${bankIndex}:${note}` : "";
    const droneKey = enabled && droneOn ? `${bankIndex}:${droneNote}` : "";
    const noteVolume = 0.27 * master / 100;
    const droneVolume = 0.085 * master / 100 * droneLevel / 35;
    if (noteKey !== this.noteKey) {
      this.stopVoice(this.noteVoice);
      this.noteVoice = null;
      if (noteKey) {
        const sample = bank.notes.reduce((nearest, current) =>
          Math.abs(current.note - note) < Math.abs(nearest.note - note) ? current : nearest);
        this.noteVoice = this.playVoice(sample, note, noteVolume);
      }
      this.noteKey = noteKey;
    }
    if (droneKey !== this.droneKey) {
      this.stopVoice(this.droneVoice);
      this.droneVoice = droneKey ? this.playVoice(bank.drone, droneNote, droneVolume) : null;
      this.droneKey = droneKey;
    }
    if (this.noteVoice) this.noteVoice.gain.gain.setTargetAtTime(noteVolume, this.context.currentTime, 0.008);
    if (this.droneVoice) this.droneVoice.gain.gain.setTargetAtTime(droneVolume, this.context.currentTime, 0.008);
  }
}
