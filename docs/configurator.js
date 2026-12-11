// OpenPipe 2026 Configurator 26.2.10, firmware support: 26.3.8
// Revision timestamp: 2026-12-07T16:55:41+10:00 (Australia/Brisbane)
"use strict";

const prefix = [0xf0, 0x7d, 0x4f, 0x50, 0x26, 1];
const GET = 1, NAME = 2, APPLY = 3, SAVE = 4, SOUND_GET = 5, SOUND_APPLY = 6, ENTER_UPDATE = 7, TONIC_APPLY = 8, TOUCH_GET = 9, NONE = 127;
const byId = id => document.getElementById(id);
const connect = byId("connect");
const connectionMode = byId("connection-mode");
const ports = byId("ports");
const port = byId("port");
const preset = byId("preset");
const apply = byId("apply");
const save = byId("save");
const status = byId("status");
const firmware = byId("firmware");
const variants = [
  "Teensy 4.0 MIDI", "XIAO MIDI", "Teensy 4.0 Audio", "XIAO Audio",
  "Teensy LC MIDI", "Teensy 3.5 MIDI", "Teensy 3.6 MIDI", "Teensy 4.1 MIDI", "Teensy 4.1 Audio",
  "ESP32-S3-Zero Audio",
];
const firmwareTargets = [
  "teensy-4.0", "xiao-rp2040", "teensy-4.0", "xiao-rp2040",
  "teensy-lc", "teensy-3.5", "teensy-3.6", "teensy-4.1", "teensy-4.1", "esp32-s3-zero",
];
const firmwareDownloadsEnabled = true;
const downloadVersion = "26.3.7";
const downloadVersionParts = downloadVersion.split(".").map(Number);

function firmwareVersionStatus(installed) {
  for (const [index, available] of downloadVersionParts.entries()) {
    if (installed[index] < available) return tr("Update available ({version})", {version: downloadVersion});
    if (installed[index] > available) return tr("Newer than the available download");
  }
  return tr("Up to date");
}
const hasAudio = variant => variant === 2 || variant === 3 || variant === 8 || variant === 9;
const isEsp32 = variant => variant === 9;
const downloadHasAudio = variant => hasAudio(variant) && !isEsp32(variant);
const isXiao = variant => variant === 1 || variant === 3;
const shouldRetryAudioStatus = state =>
  (state.variantId === 3 || isEsp32(state.variantId)) && state.audioStatus === 1;
const downloadVariants = [4, 5, 6, 2, 8, 3, 9];

function boardName(id) {
  if (isEsp32(id)) return "Waveshare ESP32-S3-Zero";
  return isXiao(id) ? "Seeed Studio XIAO RP2040" :
    `PJRC ${variants[id].replace(/ (MIDI|Audio)$/, "")}`;
}

const soundSection = byId("sound-section");
const soundChoice = byId("sound-choice");
const applySound = byId("apply-sound");
const tonicChoice = byId("tonic-choice");
const applyTonic = byId("apply-tonic");
const noteNames = ["C", "C♯", "D", "E♭", "E", "F", "F♯", "G", "A♭", "A", "B♭", "B"];
const midiName = note => noteNames[note % 12] + (Math.floor(note / 12) - 1);
const solfege = {C: "Do", D: "Re", E: "Mi", F: "Fa", G: "Sol", A: "La", B: "Si"};
function noteLabel(note) {
  const pitch = midiName(note);
  return `${pitch} · ${solfege[pitch[0]]}${pitch.slice(1)}`;
}
tonicChoice.replaceChildren(...Array.from({length: 24}, (_, i) =>
  new Option(noteLabel(i + 60), String(i + 60))));
// Sound IDs are kept stable across firmware builds.
// Display order is independent of the firmware IDs used by Apply and Save.
const fingeringLabels = [
  "OHMI Highland", "OHMI Highland (7-hole)", "Great Highland Bagpipe", "Uilleann Pipes",
  "Gaita Galega", "Gaita Asturiana", "Säckpipa",
  "Grande Cornemuse (20 pouces)",
  "Low G Chanter (Seven-Finger Tonic)", "Northumbrian Smallpipes (High G)", "Musette de Cour (Six-Finger Tonic)", "Soprano Recorder (Single Holes)",
];
const fingeringKey = label => label.normalize("NFD").replace(/\p{M}/gu, "").toUpperCase();
const fingeringOrder = fingeringLabels.map(fingeringKey);
function fingeringLabel(label) {
  return fingeringLabels[fingeringOrder.indexOf(fingeringKey(label))] ?? label;
}

const fingeringCharts = {
  "OHMI HIGHLAND": "Ohmi_Highland_fingering.png",
  "OHMI HIGHLAND (7-HOLE)": "Ohmi_Highland_fingering.png",
  "GREAT HIGHLAND BAGPIPE": "Great_Highland_Bagpipe_fingering.png",
  "UILLEANN PIPES": "Uilleann_Pipes_fingering.png",
  "GAITA GALEGA": "Gaita_Galega_fingering.png",
  "GAITA ASTURIANA": "Gaita_Asturiana_fingering.png",
  "SACKPIPA": "Sackpipa_fingering.png",
  "GRANDE CORNEMUSE (20 POUCES)": "Grande_Cornemuse_20_pouces.png",
  "LOW G CHANTER (SEVEN-FINGER TONIC)": "Low_G_Chanter_Seven_Finger_Tonic_fingering.png",
  "NORTHUMBRIAN SMALLPIPES (HIGH G)": "Northumbrian_Smallpipes_High_G_fingering.png",
  "MUSETTE DE COUR (SIX-FINGER TONIC)": "Musette_de_Cour_Six_Finger_Tonic_fingering.png",
  "SOPRANO RECORDER (SINGLE HOLES)": "Soprano_Recorder_Single_Holes_fingering.png",
};
const chartImage = byId("chart-image");
const chartLink = byId("chart-link");
const chartStatus = byId("chart-status");
let displayedChart, failedChart;
function renderChart(connected) {
  const name = connected && preset.value !== "" ? names[Number(preset.value)] : "";
  const file = name && fingeringCharts[fingeringKey(name)];
  if (file !== displayedChart) {
    displayedChart = file;
    failedChart = false;
  }
  chartLink.hidden = !file || failedChart;
  byId("chart-scroll").hidden = !file || failedChart;
  byId("chart-help").hidden = !file || failedChart;
  chartStatus.hidden = Boolean(file) && !failedChart;
  if (!file) {
    chartStatus.textContent = tr(name ? "No chart is available for this fingering." : "Connect your chanter first.");
    chartImage.removeAttribute("src");
    chartLink.removeAttribute("href");
    return;
  }
  if (failedChart) return;
  const path = `fingering-charts/${file}?v=charts-20261211`;
  if (chartImage.getAttribute("src") !== path) chartImage.src = path;
  chartImage.alt = tr("Fingering chart for {name}", {name});
  chartLink.href = path;
}
chartImage.addEventListener("error", () => {
  failedChart = true;
  chartLink.hidden = true;
  byId("chart-scroll").hidden = true;
  byId("chart-help").hidden = true;
  chartStatus.hidden = false;
  chartStatus.textContent = tr("The fingering chart could not be loaded.");
});

const hiddenFingerings = new Set([
  "OH C", "OH D", "OH 4 C", "OH 4 D", "ONE HAND 4 HOLE", "ONE HAND 4 HOLE D", "CORNEMUSE DU CENTRE (16 POUCES)",
]);
function orderedFingerings(labels) {
  const rank = name => {
    const i = fingeringOrder.indexOf(fingeringKey(name));
    return i < 0 ? fingeringOrder.length : i;
  };
  return labels.map((label, id) => ({label, id}))
    .filter(({label}) => !hiddenFingerings.has(fingeringKey(label)))
    .sort((a, b) => rank(a.label) - rank(b.label));
}

const soundNames = ["Smallpipes", "Tenor Recorder", "Legacy bank 2",
  "Great Highland Bagpipe", "Gaita Galega", "Gaita Asturiana", "Uilleann Pipes",
  "Säckpipa", "Sine Wave"];

const downloadChoice = byId("download-choice");
const downloadLink = byId("download-firmware");
if (firmwareDownloadsEnabled) {
  downloadChoice.replaceChildren(new Option(tr("Choose your board"), ""),
    ...downloadVariants.map(id => new Option(boardName(id), String(id))));
}

function renderDownload() {
  byId("download-section").hidden = !firmwareDownloadsEnabled;
  if (!firmwareDownloadsEnabled) return;
  const instructions = byId("download-instructions");
  downloadLink.parentElement.hidden = !downloadChoice.value;
  instructions.hidden = !downloadChoice.value;
  if (!downloadChoice.value) return;
  const id = Number(downloadChoice.value);
  const mode = downloadHasAudio(id) ? tr("MIDI and audio") : tr("MIDI only");
  const filenameMode = downloadHasAudio(id) ? "MIDI-and-audio" : "MIDI-only";
  const extension = isEsp32(id) ? "bin" : isXiao(id) ? "uf2" : "hex";
  downloadLink.href = `firmware/OpenPipe-${firmwareTargets[id]}-${filenameMode}-${downloadVersion}.${extension}`;
  downloadLink.textContent = tr("Download {board} {version} · {mode} (.{ext})", {board: boardName(id), version: downloadVersion, mode, ext: extension});
  instructions.textContent = isEsp32(id)
    ? tr("Flash the merged BIN at address 0x0 using Espressif’s flasher.")
    : isXiao(id)
    ? tr("Copy the downloaded UF2 to RPI-RP2 once the board is in bootloader mode.")
    : tr("Open the downloaded HEX in Teensy Loader and program the board in bootloader mode.");
}

const updateSection = byId("update-section");
const updateInstructions = byId("update-instructions");
const enterUpdate = byId("enter-update");
const updateResult = byId("update-result");

function versionAtLeast(data, patch) {
  return data[13] > 26 || (data[13] === 26 &&
    (data[14] > 1 || (data[14] === 1 && data[15] >= patch)));
}

let midi, output, inputId, pending;
let sequence = 0, generation = 0;
const identifiedPorts = new Set();
const checkedPorts = new Set();
let identification;
let names = [], deviceState, soundState, busy = false;
let liveNote = null, speakerOn = false, speakerStarting = false;
let warblNotes = [];
const warblMode = () => connectionMode.value === "warbl";
const preview = new ChanterPreview();
const speaker = byId("speaker");
const droneLevel = byId("drone-level");
const droneLevelValue = byId("drone-level-value");
droneLevel.addEventListener("input", () => {
  droneLevelValue.textContent = `${droneLevel.value}%`;
  renderLive();
});
const touchMarkers = byId("touch-markers");
let lastTouchReply = 0, touchSequence = 0, latestTouchOn = null;
let displayedTouches;
const legacySensors = [["T1", 7], ["1", 6], ["2", 5], ["3", 4], ["4", 3], ["5", 2],
  ["T2", 10], ["6", 1], ["7", 0]];
const ohmiSensors = [["T1", 7], ["1", 3], ["2", 2], ["3", 1], ["4", 10]];
const ohmi7HoleSensors = [["T1", 7], ["1", 6], ["2", 5], ["3", 4], ["4", 3]];
function presetTonic() {
  return preview.samples?.tonics[names[deviceState?.active]] ??
    preview.samples?.tonics[Object.keys(preview.samples.tonics).find(name =>
      fingeringKey(name) === fingeringKey(names[deviceState?.active] ?? ""))] ?? 69;
}

const droneFor = tonic => tonic >= 24 ? tonic - 24 : tonic % 12;

function renderLive() {
  const tonic = soundState?.tonic ?? presetTonic();
  const played = liveNote === null ? null :
    Math.max(0, Math.min(127, liveNote + (!warblMode() && preview.samples ? tonic - presetTonic() : 0)));
  byId("live-note").textContent = played === null ? "—" : noteLabel(played);
  speaker.disabled = !soundState?.mask || speakerStarting;
  speaker.setAttribute("aria-pressed", String(speakerOn));
  speaker.textContent = speakerOn ? tr("🔊 Speaker on") : tr("🔇 Speaker muted");
  preview.update(speakerOn, soundState?.sound, played, droneFor(tonic), latestTouchOn, Number(droneLevel.value));
}

function showTouches(mask) {
  const key = fingeringKey(names[deviceState.active] ?? "");
  const sensors = key === "OHMI HIGHLAND" ? ohmiSensors :
    key === "OHMI HIGHLAND (7-HOLE)" ? ohmi7HoleSensors : legacySensors;
  const display = deviceState.active + ":" + mask;
  if (display !== displayedTouches) {
    touchMarkers.replaceChildren(...sensors.map(([name, bit]) => {
      const marker = document.createElement("li");
      const touched = Boolean(mask & (1 << bit));
      marker.textContent = name;
      marker.classList.toggle("thumb", name.startsWith("T"));
      marker.classList.toggle("touched", touched);
      marker.setAttribute("aria-label", tr(touched ? "{label} touched" : "{label} open", {label: name}));
      return marker;
    }));
    displayedTouches = display;
  }
  latestTouchOn = sensors === legacySensors && !["Cornemuse du Centre (16 pouces)", "Grande Cornemuse (20 pouces)"].some(name =>
    fingeringKey(name) === fingeringKey(names[deviceState.active])) ? Boolean(mask & (1 << 10)) : null;
  touchMarkers.hidden = false;
  byId("touch-status").textContent = "";
  renderLive();
}

function pollTouches() {
  if (!deviceState || !output || busy || document.hidden) return;
  touchSequence = (touchSequence + 1) % 128;
  try {
    output.send([...prefix, TOUCH_GET, touchSequence, 0, 0xf7]);
  } catch {
    return;
  }
  if (Date.now() - lastTouchReply > 900) {
    latestTouchOn = null;
    renderLive();
    touchMarkers.hidden = true;
    byId("touch-status").textContent = tr("Sensor display requires the current firmware.");
  }
}
setInterval(pollTouches, 100);
speaker.addEventListener("click", async () => {
  if (speakerOn) {
    speakerOn = false;
    latestTouchOn = null;
    renderLive();
    return;
  }
  const attempt = generation;
  speakerStarting = true;
  renderLive();
  try {
    await preview.start();
    if (attempt === generation) speakerOn = true;
    byId("speaker-status").textContent = "";
  } catch (error) {
    byId("speaker-status").textContent = error.message;
  } finally {
    speakerStarting = false;
    render();
  }
});

function render() {
  const warbl = warblMode();
  const connected = Boolean(deviceState && (warbl ? inputId : output));
  connect.textContent = connected ? tr("Chanter connected") : tr("Connect MIDI");
  byId("warbl-help").hidden = !warbl;
  byId("fingering-section").hidden = warbl;
  byId("chart-section").hidden = warbl;
  firmware.hidden = !connected;
  if (connected) {
    if (warbl) {
      byId("board-model").textContent = deviceState.inputName;
      byId("firmware-version").textContent = tr("Computer playback only");
      byId("midi-mode").textContent = "MIDI";
    } else {
      const id = deviceState.variantId;
      const version = deviceState.versionLabel.replace(/^[AM]/, "");
      byId("board-model").textContent = boardName(id);
      byId("firmware-version").textContent =
        firmwareDownloadsEnabled
          ? tr("Firmware {version} · {status}", {version, status: firmwareVersionStatus(deviceState.versionParts)})
          : tr("Firmware {version}", {version});
      const hardware = deviceState.audioStatus;
      const mode = (hardware === undefined ? hasAudio(id) : hardware === 2) ? tr("MIDI + audio") : "MIDI";
      const detail = hardware === 1 ? tr("No audio module detected") :
        hardware === 3 ? tr("Audio module detected, setup failed") : "";
      byId("midi-mode").textContent = detail ? `${mode} · ${detail}` : mode;
    }
  }
  if (connected && !warbl && firmwareDownloadsEnabled) {
    const target = firmwareTargets[deviceState.variantId];
    downloadChoice.value = String(downloadVariants.find(id => firmwareTargets[id] === target));
  }
  downloadChoice.disabled = connected && !warbl;
  renderDownload();
  byId("firmware-tools").hidden = !firmwareDownloadsEnabled || warbl;
  updateSection.hidden = !firmwareDownloadsEnabled || !connected || warbl || !deviceState.updateSupported;
  enterUpdate.disabled = updateSection.hidden || busy;
  updateInstructions.textContent = updateSection.hidden ? "" : deviceState.updateInstructions;
  soundSection.hidden = !connected || !soundState?.mask;
  const mask = soundState?.mask || 0;
  const canChooseSound = Boolean(mask & (mask - 1));
  byId("sample-controls").hidden = !canChooseSound;
  soundChoice.disabled = soundSection.hidden || !canChooseSound || busy;
  applySound.disabled = soundChoice.disabled || Number(soundChoice.value) === soundState?.sound;
  byId("sound-current").textContent = soundNames[soundState?.sound] || "—";
  const tonicAvailable = !warbl && !soundSection.hidden && soundState?.tonic !== undefined;
  byId("tonic-controls").hidden = !tonicAvailable;
  byId("tonic-unavailable").hidden = warbl || soundSection.hidden || tonicAvailable;
  byId("tonic-readouts").hidden = !tonicAvailable;
  tonicChoice.disabled = !tonicAvailable || busy;
  applyTonic.disabled = tonicChoice.disabled || Number(tonicChoice.value) === soundState?.selectedTonic;
  byId("reset-tonic").disabled = tonicChoice.disabled;
  if (tonicAvailable) {
    byId("tonic-current").textContent = noteLabel(soundState.tonic);
    byId("drone-current").textContent = noteLabel(droneFor(soundState.tonic));
  }
  renderLive();
  renderChart(connected && !warbl);
  preset.disabled = !connected || warbl || busy;
  apply.disabled = !connected || warbl || busy || preset.value === "" || Number(preset.value) === deviceState?.active;
  save.disabled = !connected || warbl || busy || deviceState?.active === deviceState?.saved;
  byId("current").textContent = connected && !warbl ? names[deviceState.active] : "—";
  byId("startup").textContent = !connected || warbl ? "—" :
    deviceState.saved === NONE ? tr("Firmware default") : names[deviceState.saved];
}

function receive(event) {
  const data = event.data;
  if (warblMode()) {
    if (!deviceState || !inputId || event.target.id !== inputId || data.length !== 3) return;
    const type = data[0] & 0xf0;
    const key = `${data[0] & 0x0f}:${data[1]}`;
    if (type === 0x90 && data[2]) {
      warblNotes = warblNotes.filter(note => note.key !== key);
      warblNotes.push({key, pitch: data[1]});
    } else if (type === 0x80 || (type === 0x90 && !data[2])) {
      warblNotes = warblNotes.filter(note => note.key !== key);
    } else if (type === 0xb0 && (data[1] === 120 || data[1] === 123)) {
      warblNotes = warblNotes.filter(note => !note.key.startsWith(`${data[0] & 0x0f}:`));
    } else return;
    liveNote = warblNotes.length ? warblNotes[warblNotes.length - 1].pitch : null;
    renderLive();
    return;
  }
  if (identification && data.length === 20 &&
      prefix.every((byte, i) => data[i] === byte) &&
      data[6] === (GET | 0x40) && data[7] === identification.sequence &&
      data[8] === 0 && data[11] > 0 && data[11] < NONE &&
      data[9] < data[11] && (data[10] === NONE || data[10] < data[11]) &&
      data[12] < variants.length && data[16] === (hasAudio(data[12]) ? 65 : 77) &&
      data[17] <= 1 && data[18] <= 3 && data[19] === 0xf7) {
    finishIdentification(true);
    return;
  }
  if (inputId && event.target.id !== inputId) return;
  if (inputId && deviceState && data.length === 3 && ((data[0] & 0xf0) === 0x90 || (data[0] & 0xf0) === 0x80)) {
    if ((data[0] & 0xf0) === 0x90 && data[2]) liveNote = data[1];
    else if (liveNote === data[1]) liveNote = null;
    renderLive();
    return;
  }
  if (inputId && deviceState && !busy && data.length === 15 &&
      prefix.every((byte, i) => data[i] === byte) && data[6] === (TOUCH_GET | 0x40) &&
      data[7] === touchSequence && data[8] === 0 && data[14] === 0xf7) {
    lastTouchReply = Date.now();
    showTouches(data[12] | (data[13] << 7));
    return;
  }
  if (!pending || data.length < 13 ||
      !prefix.every((byte, i) => data[i] === byte) || data[data.length - 1] !== 0xf7 ||
      data[6] !== (pending.command | 0x40) || data[7] !== pending.id) return;
  if (data[11] < 1 || data[11] >= NONE || data[9] >= data[11] ||
      (data[10] !== NONE && data[10] >= data[11])) return;
  if (pending.command === GET &&
      ((data.length !== 17 && data.length !== 18 && data.length !== 19 && data.length !== 20 && data.length !== 21) || data[12] >= variants.length ||
       (data.length >= 20 && data[18] > 3) ||
       (data.length === 21 && (data[19] < 65 || data[19] > 90)) ||
       (data.length >= 18 && data[16] !== (hasAudio(data[12]) ? 65 : 77)))) return;
  const tonicReply = pending.command === TONIC_APPLY;
  const soundReply = pending.command === SOUND_GET || pending.command === SOUND_APPLY || tonicReply;
  const extendedSound = soundReply && data.length === 18;
  let soundMask = 0;
  if (soundReply) {
    if (tonicReply ? !extendedSound : (!extendedSound && data.length !== 15 && data.length !== 16)) return;
    if (extendedSound && ((data[15] !== NONE && (data[15] < 60 || data[15] > 83)) || data[16] > 127)) return;
    soundMask = data[13] | (data.length >= 16 ? data[14] << 7 : 0);
    if (soundMask >= 1 << soundNames.length ||
        (soundMask && (data[12] >= soundNames.length || !(soundMask & (1 << data[12]))))) return;
  }
  const response = pending;
  pending = undefined;
  clearTimeout(response.timer);
  if (data[8]) {
    response.reject(new Error(data[8] === 2 ? tr("The chanter could not save the preset.") :
      tonicReply ? tr("The chanter rejected that audio tonic.") :
      soundReply ? tr("The chanter rejected that sample set.") :
      response.command === ENTER_UPDATE ? tr("The chanter rejected update mode.") : tr("The chanter rejected that fingering.")));
    return;
  }
  const versionNumbers = [...data.slice(13, data.length === 20 && data[15] === 0 ? 15 : 16)];
  const versionSuffix = data.length === 21 ? String.fromCharCode(data[19]) : "";
  const versionLabel = (data.length >= 18 ? String.fromCharCode(data[16]) : hasAudio(data[12]) ? "A" : "M") +
    `${versionNumbers[0]}.${versionNumbers[1]}${versionSuffix}${versionNumbers.length > 2 ? `.${versionNumbers[2]}` : ""}`;
  inputId = event.target.id;
  response.resolve({
    active: data[9], saved: data[10], count: data[11],
    ...(response.command === GET && {
      variantId: data[12],
      versionParts: [...data.slice(13, 16)],
      audioStatus: data.length >= 20 ? data[18] : undefined,
      versionLabel,
    }),
    ...(response.command === GET && {
      soundSupported: data.length >= 20 ? data[18] === 2 : hasAudio(data[12]) && versionAtLeast(data, 2),
      updateSupported: data.length >= 19 && data[17] === 1,
      updateInstructions: isXiao(data[12])
        ? tr("Copy the {board} .uf2 file to the RPI-RP2 drive.", {board: boardName(data[12])})
        : tr("Program the {board} .hex file with Teensy Loader.", {board: boardName(data[12])}),
    }),
    ...(soundReply && {sound: data[12], mask: soundMask}),
    ...(extendedSound && {selectedTonic: data[15], tonic: data[16]}),
    name: String.fromCharCode(...data.slice(12, -1)),
  });
}

function request(command, value = 0) {
  return new Promise((resolve, reject) => {
    const id = sequence = (sequence + 1) % 128;
    const timer = setTimeout(() => {
      pending = undefined;
      reject(new Error(tr("No reply. Select the OpenPipe MIDI port and check that the updated firmware is installed.")));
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
    pending.reject(new Error(tr("MIDI device changed.")));
    pending = undefined;
  }
  output = warblMode() ? undefined : midi.outputs.get(id);
  inputId = undefined;
  deviceState = undefined;
  soundState = undefined;
  liveNote = null;
  warblNotes = [];
  latestTouchOn = null;
  speakerOn = false;
  touchMarkers.hidden = true;
  displayedTouches = undefined;
  lastTouchReply = Date.now();
  byId("touch-status").textContent = output ? tr("Reading sensors…") : tr("Connect your chanter first.");
  names = [];
  if (warblMode()) {
    const input = midi.inputs.get(id);
    if (input?.state === "connected") {
      inputId = id;
      deviceState = {kind: "warbl", inputName: input.name || tr("MIDI input")};
      soundState = {mask: 0x1f8, sound: 3, browserOnly: true};
      soundChoice.replaceChildren(...[3, 4, 5, 6, 7, 8].map(bank =>
        new Option(soundNames[bank], String(bank))));
      soundChoice.value = String(soundState.sound);
      status.textContent = tr("WARBL playback connected. Turn on the computer speaker to play.");
    } else {
      status.textContent = tr("Choose a WARBL MIDI input.");
    }
    busy = false;
    render();
    return;
  }
  busy = Boolean(output);
  preset.replaceChildren(new Option(output ? tr("Reading presets…") : tr("Connect your chanter first"), ""));
  render();
  status.textContent = output ? tr("Reading fingering presets from the chanter…") : tr("Choose an OpenPipe MIDI device.");
  if (!output) {
    identifyNextPort();
    return;
  }
  try {
    if (identification) await new Promise(resolve => identification.waiters.push(resolve));
    if (attempt !== generation) return;
    let state = await request(GET, 4);
    if (state.audioStatus === undefined) state = await request(GET, 3);
    if (state.audioStatus === undefined) state = await request(GET, 2);
    const labels = [];
    for (let i = 0; i < state.count; i++) {
      labels.push((await request(NAME, i)).name || tr("Fingering {number}", {number: i + 1}));
    }
    if (attempt !== generation) return;
    if (shouldRetryAudioStatus(state)) {
      // The DAC may still be held in reset when MIDI first responds.
      await new Promise(resolve => setTimeout(resolve, 1500));
      if (attempt !== generation) return;
      state = await request(GET, 3);
      if (attempt !== generation) return;
    }
    names = labels.map(fingeringLabel);
    deviceState = state;
    identifiedPorts.add(id);
    renderPortOptions();
    const choices = orderedFingerings(labels);
    preset.replaceChildren(...choices.map(({label, id}) =>
      new Option(fingeringLabel(label), String(id))));
    preset.value = String(choices.some(({id}) => id === state.active) ? state.active : (choices[0]?.id ?? ""));
    status.textContent = "";
    const sounds = state.soundSupported ? await request(SOUND_GET, 1) : null;
    if (attempt !== generation) return;
    soundState = sounds ?? {mask: 0x1f8, sound: 3, browserOnly: true};
    await preview.loadSamples().catch(error => {
      if (attempt === generation) byId("speaker-status").textContent = error.message;
    });
    if (attempt !== generation) return;
    if (soundState.browserOnly) soundState.tonic = presetTonic();
    const soundOrder = [3, 4, 5, 6, 7, 0, 1, 2, 8];
    soundChoice.replaceChildren(...soundOrder.flatMap(id =>
      soundState.mask & (1 << id) ? [new Option(soundNames[id], String(id))] : []));
    soundChoice.value = String(soundState.sound);
    if (soundState.tonic !== undefined) updateTonicChoice(soundState.tonic);
  } catch (error) {
    if (attempt === generation) status.textContent = error.message;
  } finally {
    if (attempt === generation) { busy = false; render(); }
  }
}

function renderPortOptions() {
  const selected = port.value;
  if (warblMode()) {
    const inputs = [...midi.inputs.values()].filter(item => item.state === "connected");
    port.replaceChildren(new Option(tr("Choose a device"), ""),
      ...inputs.map(item => new Option(item.name || tr("MIDI input"), item.id)));
    if (inputs.some(item => item.id === selected)) port.value = selected;
    return;
  }
  const outputs = [...midi.outputs.values()].filter(item => item.state === "connected");
  const identified = outputs.filter(item => identifiedPorts.has(item.id));
  port.replaceChildren(new Option(tr("Choose a device"), ""),
    ...outputs.map(item => {
      const index = identified.findIndex(candidate => candidate.id === item.id);
      const label = index < 0 ? item.name || tr("MIDI output") :
        identified.length === 1 ? "OpenPipe2026" : `OpenPipe2026 (${index + 1})`;
      return new Option(label, item.id);
    }));
  if (outputs.some(item => item.id === selected)) port.value = selected;
}

function finishIdentification(found) {
  const probe = identification;
  if (!probe) return;
  identification = undefined;
  clearTimeout(probe.timer);
  if (found && midi.outputs.get(probe.id)?.state === "connected") {
    identifiedPorts.add(probe.id);
    renderPortOptions();
  }
  for (const resolve of probe.waiters) resolve();
  identifyNextPort();
}

function identifyNextPort() {
  if (warblMode() || identification || !midi || output) return;
  const item = [...midi.outputs.values()].find(candidate =>
    candidate.state === "connected" && !checkedPorts.has(candidate.id));
  if (!item) {
    if (!port.value && midi.outputs.size) status.textContent = tr("Choose an OpenPipe MIDI device.");
    return;
  }
  if (!port.value) status.textContent = tr("Identifying OpenPipe MIDI devices…");
  checkedPorts.add(item.id);
  const id = item.id;
  const probeSequence = sequence = (sequence + 1) % 128;
  const timer = setTimeout(() => finishIdentification(false), 2000);
  identification = {id, sequence: probeSequence, timer, waiters: []};
  try {
    item.send([...prefix, GET, probeSequence, 3, 0xf7]);
  } catch (error) {
    console.warn("Could not identify MIDI output:", error);
    finishIdentification(false);
  }
}

function refreshPorts() {
  const selected = port.value;
  for (const input of midi.inputs.values()) input.onmidimessage = receive;
  if (warblMode()) {
    const inputs = [...midi.inputs.values()].filter(item => item.state === "connected");
    renderPortOptions();
    if (inputs.some(item => item.id === selected)) port.value = selected;
    else if (selected) selectDevice("");
    else status.textContent = tr("Choose a WARBL MIDI input.");
    return;
  }
  const outputs = [...midi.outputs.values()].filter(item => item.state === "connected");
  const connectedIds = new Set(outputs.map(item => item.id));
  for (const id of identifiedPorts) if (!connectedIds.has(id)) identifiedPorts.delete(id);
  for (const id of checkedPorts) if (!connectedIds.has(id)) checkedPorts.delete(id);
  renderPortOptions();
  if (outputs.some(item => item.id === selected)) {
    port.value = selected;
  } else if (!selected && outputs.length === 1) {
    port.value = outputs[0].id;
    selectDevice(port.value);
  } else {
    if (selected) selectDevice("");
    status.textContent = outputs.length ? tr("Choose an OpenPipe MIDI device.") : tr("Connect the chanter via USB MIDI or BLE MIDI on the ESP32.");
  }
  identifyNextPort();
}

function updateTonicChoice(tonic) {
  const displayedNote = tonic >= 60 && tonic <= 83 ? tonic : 60 + tonic % 12;
  tonicChoice.value = String(displayedNote);
}

async function change(command, override) {
  const attempt = generation;
  busy = true;
  render();
  try {
    const argument = override ?? (command === SOUND_APPLY ? Number(soundChoice.value) :
      command === TONIC_APPLY ? Number(tonicChoice.value) :
      command === APPLY ? Number(preset.value) : 0);
    const resetTonic = command === TONIC_APPLY && argument === NONE;
    if (soundState?.browserOnly && (command === SOUND_APPLY || command === TONIC_APPLY)) {
      if (command === SOUND_APPLY) soundState.sound = argument;
      else {
        soundState.selectedTonic = resetTonic ? undefined : argument;
        soundState.tonic = resetTonic ? presetTonic() : argument;
        updateTonicChoice(soundState.tonic);
      }
      status.textContent = resetTonic ? tr("Default chanter tonic restored.") : tr("Computer playback settings applied.");
      return;
    }
    const state = await request(command, argument);
    if (attempt !== generation) return;
    if (command === SOUND_APPLY || command === TONIC_APPLY) {
      soundState = {...soundState, ...state};
      soundChoice.value = String(state.sound);
      if (command === TONIC_APPLY) updateTonicChoice(state.tonic);
      status.textContent = resetTonic ? tr("Default chanter tonic restored.") :
        command === TONIC_APPLY ? tr("Chanter tonic applied.") : tr("Sample set applied.");
      return;
    }
    deviceState = {...deviceState, ...state};
    if (command === APPLY) latestTouchOn = null;
    if (command === APPLY && soundState?.browserOnly) {
      soundState.tonic = soundState.selectedTonic ?? presetTonic();
      updateTonicChoice(soundState.tonic);
    } else if (command === APPLY && soundState?.tonic !== undefined) {
      const sounds = await request(SOUND_GET, 1);
      if (attempt !== generation) return;
      soundState = sounds;
      updateTonicChoice(sounds.tonic);
    }
    status.textContent = command === APPLY ? tr("Fingering applied.") : tr("Startup fingering saved.");
  } catch (error) {
    if (attempt === generation) status.textContent = error.message;
  } finally {
    if (attempt === generation) { busy = false; render(); }
  }
}

connect.addEventListener("click", async () => {
  if (!navigator.requestMIDIAccess) {
    status.textContent = tr("Web MIDI is unavailable here. Open the HTTPS page in desktop Chrome or Edge.");
    return;
  }
  connect.disabled = true;
  try {
    const needsSysex = !warblMode();
    const access = await navigator.requestMIDIAccess({sysex: needsSysex});
    if (needsSysex !== !warblMode()) {
      status.textContent = tr("Connect MIDI again after changing mode.");
      connect.disabled = false;
      return;
    }
    midi = access;
    if (needsSysex && !midi.sysexEnabled) throw new Error(tr("Allow SysEx MIDI access in the browser and try again."));
    midi.onstatechange = refreshPorts;
    ports.hidden = false;
    refreshPorts();
  } catch (error) {
    status.textContent = tr("Could not open MIDI. {detail}", {detail: error.message});
    connect.disabled = false;
  }
});
port.addEventListener("change", () => selectDevice(port.value));
connectionMode.addEventListener("change", () => {
  if (!midi) { render(); return; }
  port.value = "";
  selectDevice("");
  if (!warblMode() && !midi.sysexEnabled) {
    midi.onstatechange = null;
    for (const input of midi.inputs.values()) input.onmidimessage = null;
    midi = undefined;
    ports.hidden = true;
    connect.disabled = false;
    status.textContent = tr("Connect MIDI again to allow OpenPipe configuration.");
    return;
  }
  refreshPorts();
});
preset.addEventListener("change", render);
apply.addEventListener("click", () => change(APPLY));
save.addEventListener("click", () => change(SAVE));
soundChoice.addEventListener("change", render);
downloadChoice.addEventListener("change", renderDownload);
renderDownload();
applySound.addEventListener("click", () => change(SOUND_APPLY));
tonicChoice.addEventListener("change", render);
applyTonic.addEventListener("click", () => change(TONIC_APPLY));
byId("reset-tonic").addEventListener("click", () => change(TONIC_APPLY, NONE));

enterUpdate.addEventListener("click", async () => {
  if (enterUpdate.disabled || !window.confirm(tr("Enter firmware update mode? The chanter will stop playing and disconnect from MIDI."))) return;
  const attempt = generation;
  const instructions = deviceState.updateInstructions;
  busy = true;
  updateResult.hidden = true;
  render();
  try {
    await request(ENTER_UPDATE, 0x55);
    updateResult.textContent = tr("Update mode requested. {instructions}", {instructions});
    updateResult.hidden = false;
  } catch (error) {
    if (attempt === generation) status.textContent = error.message;
  } finally {
    if (attempt === generation) {
      busy = false;
      render();
    }
  }
});
