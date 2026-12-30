"use strict";

const sim = id => document.getElementById(id);
const names = ["C", "C♯", "D", "E♭", "E", "F", "F♯", "G", "A♭", "A", "B♭", "B"];
const solfege = {C: "Do", D: "Re", E: "Mi", F: "Fa", G: "Sol", A: "La", B: "Si"};
function noteLabel(note) {
  const pitch = names[note % 12] + (Math.floor(note / 12) - 1);
  return `${pitch} · ${solfege[pitch[0]]}${pitch.slice(1)}`;
}

const standardSensors = [["T1", 7], ["1", 6], ["2", 5], ["3", 4], ["4", 3],
  ["5", 2], ["T2", 10], ["6", 1], ["7", 0]];
const ohmiSensors = [["T1", 7], ["1", 3], ["2", 2], ["3", 1], ["4", 10]];
const ohmi7Sensors = [["T1", 7], ["1", 6], ["2", 5], ["3", 4], ["4", 3]];
const charts = {
  "GAITA GALEGA": "Gaita_Galega_fingering.svg",
  "GAITA ASTURIANA": "Gaita_Asturiana_fingering.svg",
  "GREAT HIGHLAND BAGPIPE": "Great_Highland_Bagpipe_fingering.svg",
  "4-hole Highland": "Ohmi_Highland_fingering.svg",
  "OHMI HIGHLAND (7-HOLE)": "Ohmi_Highland_7_Hole_fingering.svg",
  "OH 4 C": "OH_4_C_fingering.svg",
  "OH 4 D": "OH_4_D_fingering.svg",
  "Single Hole Recorder": "OpenPipe_Single_Hole_Recorder.svg",
  "Sackpipa": "Sackpipa_fingering.svg",
  "Uilleann Pipes": "Uilleann_Pipes_fingering.svg",
  "Northumbrian Smallpipes (High G)": "Northumbrian_Smallpipes_High_G_fingering.svg",
  "Musette de Cour (Six-Finger Tonic)": "Musette_de_Cour_Six_Finger_Tonic_fingering.svg",
};
const labels = {
  "GAITA GALEGA": "Gaita Galega", "GAITA ASTURIANA": "Gaita Asturiana",
  "GREAT HIGHLAND BAGPIPE": "Great Highland Bagpipe", "4-hole Highland": "4-hole Highland",
  "OHMI HIGHLAND (7-HOLE)": "OHMI Highland (7-hole)", "Sackpipa": "Säckpipa",
};

let presets, banks, audio, manualMask = 0, droneOverride = null;
let enabled = false, userMuted = false, starting;
const preset = () => presets[Number(sim("sim-preset").value)];
const bankIndex = () => Number(sim("sim-sound").value);
const tonic = () => Number(sim("sim-tonic").value);
const droneNote = () => Number(sim("sim-drone").value);
const autoOn = () => preset().usesOn && sim("sim-auto-on").checked;
const touchMask = () => manualMask | (autoOn() ? 1 << 10 : 0);

function renderStaff(note) {
  sim("staff-note").setAttribute("visibility", note === null ? "hidden" : "visible");
  if (note === null) return;
  const steps = [0, 0, 1, 2, 2, 3, 3, 4, 5, 5, 6, 6];
  const index = ((note % 12) + 12) % 12;
  const y = 82 - ((Math.floor(note / 12) - 1) * 7 + steps[index] - 28) * 5;
  let ledgers = "";
  for (let line = 82; line <= y; line += 10) ledgers += `M82 ${line}h32 `;
  for (let line = 22; line >= y; line -= 10) ledgers += `M82 ${line}h32 `;
  const stemEnd = y + (y >= 52 ? -28 : 28);
  const top = Math.min(0, y - 14, stemEnd - 2);
  const bottom = Math.max(104, y + 14, stemEnd + 2);
  sim("live-staff").setAttribute("viewBox", `0 ${top} 140 ${bottom - top}`);
  sim("staff-ledgers").setAttribute("d", ledgers.trim());
  sim("staff-notehead").setAttribute("cy", y);
  sim("staff-stem").setAttribute("d", `M${y >= 52 ? 104 : 92} ${y}V${stemEnd}`);
  sim("staff-accidental").textContent = names[index].slice(1);
  sim("staff-accidental").setAttribute("y", y + 7);
}

function updateAudio() {
  const rawNote = simulationNote(preset(), touchMask());
  const note = rawNote === null ? null : Math.max(0, Math.min(127, rawNote + tonic() - preset().tonic));
  sim("live-note").textContent = note === null ? "—" : noteLabel(note);
  renderStaff(note === null ? null : note - 12 * (Math.floor(tonic() / 12) - 5));
  sim("tonic-current").textContent = noteLabel(tonic());
  sim("drone-current").textContent = noteLabel(droneNote());
  sim("sim-audio").textContent = enabled ? "Mute sound" : "Enable sound";
  sim("sim-audio").setAttribute("aria-pressed", String(enabled));
  const droneOn = preset().usesOn ? Boolean(touchMask() & (1 << 10)) : note !== null;
  audio.update(enabled, banks[bankIndex()], bankIndex(), note, droneNote(), droneOn,
    Number(sim("sim-volume").value), Number(sim("sim-drone-level").value));
}

async function enableAudio() {
  if (enabled) return;
  try {
    starting ??= audio.start().finally(() => { starting = null; });
    await starting;
    enabled = true;
    sim("sim-status").textContent = "Sound is on. Tap sensors to play.";
    updateAudio();
  } catch (error) {
    enabled = false;
    sim("sim-status").textContent = `Could not enable sound: ${error.message}`;
    updateAudio();
  }
}

function renderSensors() {
  const current = preset();
  const sensors = current.name === "4-hole Highland" ? ohmiSensors :
    current.name === "OHMI HIGHLAND (7-HOLE)" ? ohmi7Sensors :
    current.name === "Single Hole Recorder" ? standardSensors.filter(([,bit]) => bit !== 10) : standardSensors;
  const mask = touchMask();
  sim("sim-auto-on-label").hidden = !current.usesOn;
  sim("sim-touch-help").textContent = current.name === "GAITA GALEGA"
    ? "T2 is the on switch. For C#7-C8, keep T1 and hole 1 open."
    : current.usesOn
    ? "T2 is the on switch for this fingering. Turn off automatic T2 to control it yourself."
    : "Tap each sensor to change its covered or open state.";
  sim("sim-sensors").replaceChildren(...sensors.map(([name, bit]) => {
    const button = document.createElement("button");
    const touched = Boolean(mask & (1 << bit));
    button.type = "button";
    button.textContent = name;
    button.setAttribute("aria-pressed", String(touched));
    button.setAttribute("aria-label", `Sensor ${name}`);
    button.disabled = bit === 10 && autoOn();
    button.addEventListener("click", () => {
      manualMask ^= 1 << bit;
      renderSensors();
      updateAudio();
      if (!userMuted) enableAudio();
    });
    return button;
  }));
}

function renderChart() {
  const name = preset().name;
  const file = charts[name];
  sim("sim-chart-status").hidden = Boolean(file);
  sim("sim-chart-status").textContent = "No chart is available for this fingering.";
  sim("sim-chart-link").hidden = !file;
  if (file) {
    const path = `fingering-charts/${file}?v=26.2.57`;
    sim("sim-chart").src = path;
    sim("sim-chart").alt = `Fingering chart for ${labels[name] || name}`;
    sim("sim-chart-link").href = path;
  } else {
    sim("sim-chart").removeAttribute("src");
    sim("sim-chart-link").removeAttribute("href");
  }
}

function resetTuning() {
  droneOverride = null;
  sim("sim-tonic").value = String(preset().tonic);
  sim("sim-drone").value = String(preset().tonic - 24);
}

async function loadJSON(path) {
  const response = await fetch(path);
  if (!response.ok) throw new Error(`${path}: HTTP ${response.status}`);
  return response.json();
}

async function initialize() {
  try {
    const [data, preview] = await Promise.all([
      loadJSON("simulation-data.json?v=26.2.71"), loadJSON("preview-samples.json"),
    ]);
    presets = data.fingerings.filter(item=>charts[item.name]);
    banks = simulationBanks(preview, data.traverso);
    if (!presets.length || banks.some(bank => !bank.notes.length || !bank.drone.pcm.length)) {
      throw new Error("Simulation data is incomplete.");
    }
    audio = new SimulationAudio(preview.sampleRate);
    sim("sim-preset").replaceChildren(...presets.map((item, index) =>
      new Option(labels[item.name] || item.name, String(index))));
    sim("sim-sound").replaceChildren(...banks.map((item, index) => new Option(item.name, String(index))));
    sim("sim-tonic").replaceChildren(...Array.from({length: 24}, (_, i) =>
      new Option(noteLabel(i + 60), String(i + 60))));
    sim("sim-drone").replaceChildren(...Array.from({length: 60}, (_, i) =>
      new Option(noteLabel(i + 24), String(i + 24))));
    resetTuning();
    for (const id of ["sim-preset", "sim-sound", "sim-tonic", "sim-drone",
      "sim-reset-tuning", "sim-clear", "sim-audio"]) sim(id).disabled = false;
    renderSensors();
    renderChart();
    updateAudio();
    sim("sim-status").textContent = "Ready. Tap a sensor or enable sound to play.";
  } catch (error) {
    sim("sim-status").textContent = `Could not load the simulator: ${error.message}`;
  }
}

sim("sim-audio").addEventListener("click", () => {
  if (enabled) {
    enabled = false;
    userMuted = true;
    sim("sim-status").textContent = "Sound is muted.";
    updateAudio();
  } else {
    userMuted = false;
    enableAudio();
  }
});
sim("sim-preset").addEventListener("change", () => {
  manualMask = 0;
  resetTuning();
  renderSensors();
  renderChart();
  updateAudio();
});
sim("sim-sound").addEventListener("change", updateAudio);
sim("sim-tonic").addEventListener("change", () => {
  let pitch=tonic()+(droneOverride ?? -24);
  while(pitch<24)pitch+=12;
  while(pitch>83)pitch-=12;
  sim("sim-drone").value=String(pitch);
  updateAudio();
});
sim("sim-drone").addEventListener("change", () => { droneOverride = droneNote()-tonic(); updateAudio(); });
sim("sim-reset-tuning").addEventListener("click", () => { resetTuning(); updateAudio(); });
sim("sim-auto-on").addEventListener("change", () => { renderSensors(); updateAudio(); });
sim("sim-clear").addEventListener("click", () => { manualMask = 0; renderSensors(); updateAudio(); });
sim("sim-volume").addEventListener("input", () => {
  sim("sim-volume-value").textContent = `${sim("sim-volume").value}%`;
  if (audio) updateAudio();
});
sim("sim-drone-level").addEventListener("input", () => {
  sim("sim-drone-value").textContent = `${sim("sim-drone-level").value}%`;
  if (audio) updateAudio();
});
sim("sim-chart").addEventListener("error", () => {
  sim("sim-chart-link").hidden = true;
  sim("sim-chart-status").hidden = false;
  sim("sim-chart-status").textContent = "The fingering chart could not be loaded.";
});
initialize();
