"use strict";

const prefix = [0xf0, 0x7d, 0x4f, 0x50, 0x26, 1];
const GET = 1, NAME = 2, APPLY = 3, SAVE = 4, SOUND_GET = 5, SOUND_APPLY = 6, NONE = 127;
const byId = id => document.getElementById(id);
const connect = byId("connect");
const ports = byId("ports");
const port = byId("port");
const preset = byId("preset");
const apply = byId("apply");
const save = byId("save");
const status = byId("status");
const firmware = byId("firmware");
const variants = ["Teensy MIDI", "XIAO MIDI", "Teensy Audio", "XIAO Audio"];

const soundSection = byId("sound-section");
const soundChoice = byId("sound-choice");
const applySound = byId("apply-sound");
const soundNames = ["Smallpipes", "Tenor Recorder", "Classic eChanter Highland"];

let midi, output, inputId, pending;
let sequence = 0, generation = 0;
let names = [], deviceState, soundState, busy = false;

function render() {
  const connected = Boolean(deviceState && output);
  firmware.hidden = !connected;
  firmware.textContent = connected ? `${deviceState.variant} · Firmware ${deviceState.versionLabel}` : "";
  soundSection.hidden = !connected || !soundState?.mask;
  soundChoice.disabled = soundSection.hidden || busy;
  applySound.disabled = soundChoice.disabled || Number(soundChoice.value) === soundState?.sound;
  byId("sound-current").textContent = soundNames[soundState?.sound] || "—";
  preset.disabled = !connected || busy;
  apply.disabled = !connected || busy || Number(preset.value) === deviceState?.active;
  save.disabled = !connected || busy || deviceState?.active === deviceState?.saved;
  byId("current").textContent = connected ? names[deviceState.active] : "—";
  byId("startup").textContent = !connected ? "—" :
    deviceState.saved === NONE ? "Firmware default" : names[deviceState.saved];
}

function receive(event) {
  const data = event.data;
  if (!pending || (inputId && event.target.id !== inputId) || data.length < 13 ||
      !prefix.every((byte, i) => data[i] === byte) || data[data.length - 1] !== 0xf7 ||
      data[6] !== (pending.command | 0x40) || data[7] !== pending.id) return;
  if (data[11] < 1 || data[11] >= NONE || data[9] >= data[11] ||
      (data[10] !== NONE && data[10] >= data[11])) return;
  if (pending.command === GET &&
      ((data.length !== 17 && data.length !== 18) || data[12] >= variants.length ||
       (data.length === 18 && data[16] !== (data[12] >= 2 ? 65 : 77)))) return;
  const soundReply = pending.command === SOUND_GET || pending.command === SOUND_APPLY;
  if (soundReply && (data.length !== 15 || data[13] > 7 ||
      (data[13] && (data[12] >= soundNames.length || !(data[13] & (1 << data[12])))))) return;
  const response = pending;
  pending = undefined;
  clearTimeout(response.timer);
  if (data[8]) {
    response.reject(new Error(data[8] === 2 ? "The chanter could not save the preset." :
      soundReply ? "The chanter rejected that sample set." : "The chanter rejected that fingering."));
    return;
  }
  inputId = event.target.id;
  response.resolve({
    active: data[9], saved: data[10], count: data[11],
    ...(response.command === GET && {
      variant: variants[data[12]],
      versionLabel: (data.length === 18 ? String.fromCharCode(data[16]) : data[12] >= 2 ? "A" : "M") +
        [...data.slice(13, 16)].join("."),
    }),
    ...(response.command === GET && {
      soundSupported: data[12] >= 2 && (data[13] > 26 ||
        (data[13] === 26 && (data[14] > 1 || (data[14] === 1 && data[15] >= 2)))),
    }),
    ...(soundReply && {sound: data[12], mask: data[13]}),
    name: String.fromCharCode(...data.slice(12, -1)),
  });
}

function request(command, value = 0) {
  return new Promise((resolve, reject) => {
    const id = sequence = (sequence + 1) % 128;
    const timer = setTimeout(() => {
      pending = undefined;
      reject(new Error("No reply. Select the OpenPipe MIDI port and check that the updated firmware is installed."));
    }, 2000);
    pending = {command, id, resolve, reject, timer};
    try {
      output.send([...prefix, command, id, value, 0xf7]);
    } catch (error) {
      clearTimeout(timer);
      pending = undefined;
      reject(error);
    }
  });
}

async function selectDevice(id) {
  const attempt = ++generation;
  if (pending) {
    clearTimeout(pending.timer);
    pending.reject(new Error("MIDI device changed."));
    pending = undefined;
  }
  output = midi.outputs.get(id);
  inputId = undefined;
  deviceState = undefined;
  soundState = undefined;
  names = [];
  busy = Boolean(output);
  preset.replaceChildren(new Option(output ? "Reading presets…" : "Connect your chanter first", ""));
  render();
  status.textContent = output ? "Reading fingering presets from the chanter…" : "Choose an OpenPipe MIDI device.";
  if (!output) return;
  try {
    const state = await request(GET, 1);
    const labels = [];
    for (let i = 0; i < state.count; i++) {
      labels.push((await request(NAME, i)).name || `Fingering ${i + 1}`);
    }
    if (attempt !== generation) return;
    names = labels;
    deviceState = state;
    preset.replaceChildren(...labels.map((label, i) => new Option(label, String(i))));
    preset.value = String(state.active);
    status.textContent = "Chanter connected.";
    if (state.soundSupported) {
      const sounds = await request(SOUND_GET);
      if (attempt !== generation) return;
      soundState = sounds;
      soundChoice.replaceChildren(...soundNames.flatMap((label, i) =>
        sounds.mask & (1 << i) ? [new Option(label, String(i))] : []));
      soundChoice.value = String(sounds.sound);
    }
  } catch (error) {
    if (attempt === generation) status.textContent = error.message;
  } finally {
    if (attempt === generation) { busy = false; render(); }
  }
}

function refreshPorts() {
  const selected = port.value;
  for (const input of midi.inputs.values()) input.onmidimessage = receive;
  const outputs = [...midi.outputs.values()].filter(item => item.state === "connected");
  port.replaceChildren(new Option("Choose a device", ""),
    ...outputs.map(item => new Option(item.name || "MIDI output", item.id)));
  if (outputs.some(item => item.id === selected)) {
    port.value = selected;
  } else if (!selected && outputs.length === 1) {
    port.value = outputs[0].id;
    selectDevice(port.value);
  } else {
    if (selected) selectDevice("");
    status.textContent = outputs.length ? "Choose an OpenPipe MIDI device." : "Plug in the chanter over USB.";
  }
}

async function change(command) {
  const attempt = generation;
  busy = true;
  render();
  try {
    const state = await request(command, command === SOUND_APPLY ? Number(soundChoice.value) :
      command === APPLY ? Number(preset.value) : 0);
    if (attempt !== generation) return;
    if (command === SOUND_APPLY) {
      soundState = state;
      soundChoice.value = String(state.sound);
      status.textContent = "Sample set applied.";
      return;
    }
    deviceState = {...deviceState, ...state};
    status.textContent = command === APPLY ? "Fingering applied." : "Startup fingering saved.";
  } catch (error) {
    if (attempt === generation) status.textContent = error.message;
  } finally {
    if (attempt === generation) { busy = false; render(); }
  }
}

connect.addEventListener("click", async () => {
  if (!navigator.requestMIDIAccess) {
    status.textContent = "Web MIDI is unavailable here. Open the HTTPS page in desktop Chrome or Edge.";
    return;
  }
  connect.disabled = true;
  try {
    midi = await navigator.requestMIDIAccess({sysex: true});
    if (!midi.sysexEnabled) throw new Error("Allow SysEx MIDI access in the browser and try again.");
    midi.onstatechange = refreshPorts;
    ports.hidden = false;
    refreshPorts();
  } catch (error) {
    status.textContent = `Could not open USB MIDI. ${error.message}`;
    connect.disabled = false;
  }
});
port.addEventListener("change", () => selectDevice(port.value));
preset.addEventListener("change", render);
apply.addEventListener("click", () => change(APPLY));
save.addEventListener("click", () => change(SAVE));
soundChoice.addEventListener("change", render);
applySound.addEventListener("click", () => change(SOUND_APPLY));
