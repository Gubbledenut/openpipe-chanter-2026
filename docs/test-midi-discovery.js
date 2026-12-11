// Run with JavaScriptCore's jsc or Node.js from the repository root.
const source = typeof readFile === "function"
  ? readFile("docs/configurator.js")
  : require("fs").readFileSync("docs/configurator.js", "utf8");

const setup = `
const elements = new Map();
function element(id) {
  if (!elements.has(id)) elements.set(id, {
    value: "", hidden: false, disabled: false, open: false, options: [],
    parentElement: {}, style: {}, classList: {toggle() {}},
    listeners: {},
    addEventListener(type, fn) { this.listeners[type] = fn; }, setAttribute() {},
    getAttribute(name) { return this[name] ?? null; },
    removeAttribute(name) { delete this[name]; },
    replaceChildren(...children) { this.options = children; this.value = children[0]?.value || ""; },
  });
  return elements.get(id);
}
const document = {getElementById: element, createElement: () => ({
  classList: {
    values: new Set(),
    toggle(name, enabled) { if (enabled) this.values.add(name); else this.values.delete(name); },
  },
  setAttribute() {},
}), hidden: false};
const window = {};
const tr = text => text;
class Option { constructor(text, value) { this.text = text; this.value = value; } }
class ChanterPreview {
  update(...args) { this.lastUpdate = args; }
}
let timerId = 0;
const timers = new Map();
function setTimeout(fn) { const id = ++timerId; timers.set(id, fn); return id; }
function clearTimeout(id) { timers.delete(id); }
function setInterval() {}
`;

const tests = `
function assert(condition, message) { if (!condition) throw new Error(message); }
function reply(seq, variant) {
  return [...prefix, GET | 0x40, seq, 0, 0, NONE, 15, variant, 26, 3, 7,
    hasAudio(variant) ? 65 : 77, 1, 0, 0xf7];
}
const messages = [];
function makeOutput(id, name) {
  return {id, name, state: "connected", send(data) { messages.push({id, data}); }};
}
const keyboard = makeOutput("keyboard", "Keyboard");
const teensy = makeOutput("teensy", "Teensy MIDI");
const xiao = makeOutput("xiao", "XIAO RP2040");
midi = {outputs: new Map([[keyboard.id, keyboard], [teensy.id, teensy], [xiao.id, xiao]]),
        inputs: new Map([["input", {}]])};
refreshPorts();
assert(messages[0].id === "keyboard" && messages[0].data[6] === GET, "first probe is read-only");
timers.get(identification.timer)();
assert(messages[1].id === "teensy", "scanner continues past an unrelated device");
const wrong = reply(identification.sequence, 2);
wrong[8] = 1;
receive({data: wrong, target: {id: "input"}});
assert(!identifiedPorts.has("teensy"), "reject unsuccessful responses");
receive({data: reply(identification.sequence, 2), target: {id: "input"}});
assert(port.options[1].text === "Keyboard", "unrelated MIDI device remains unchanged");
assert(port.options[2].text === "OpenPipe2026" && port.options[2].value === "teensy", "verified device keeps its port ID");
assert(messages[2].id === "xiao", "scanner checks the next output");
receive({data: reply(identification.sequence, 3), target: {id: "input"}});
assert(port.options[2].text === "OpenPipe2026 (1)" && port.options[3].text === "OpenPipe2026 (2)", "multiple chanters remain distinguishable");
assert(boardName(2) === "PJRC Teensy 4.0" && boardName(3) === "Seeed Studio XIAO RP2040", "board details are unchanged");
assert(shouldRetryAudioStatus({variantId: 9, audioStatus: 1}), "retry ESP32 audio detection during startup");
assert(shouldRetryAudioStatus({variantId: 3, audioStatus: 1}), "retain XIAO audio detection retry");
assert(!shouldRetryAudioStatus({variantId: 9, audioStatus: 2}) &&
  !shouldRetryAudioStatus({variantId: 9, audioStatus: 0}), "do not retry ready or unsupported audio");
port.value = "xiao";
renderPortOptions();
assert(port.value === "xiao", "selection survives relabeling");
xiao.state = "disconnected";
output = teensy;
refreshPorts();
assert(!identifiedPorts.has("xiao") && !checkedPorts.has("xiao"), "disconnected devices are forgotten");
output = undefined;
const other = makeOutput("other", "Other");
const waiting = makeOutput("waiting", "Another output");
midi.outputs.set(other.id, other);
midi.outputs.set(waiting.id, waiting);
identifyNextPort();
assert(identification.id === "other", "scanner resumes when no port is selected");
let released = false;
identification.waiters.push(() => { released = true; });
output = teensy;
timers.get(identification.timer)();
assert(released && !checkedPorts.has("waiting"), "selection waits for discovery and stops further probes");

assert(fingeringLabels.every(name => fingeringCharts[fingeringKey(name)]), "all listed presets have a chart");
names = ["OHMI Highland", "OHMI Highland (7-hole)", "Säckpipa", "Unknown"];
preset.value = "0";
renderChart(true);
assert(!chartLink.hidden && chartImage.src === "fingering-charts/Ohmi_Highland_fingering.png?v=charts-20261211", "original OHMI chart is shown");
preset.value = "1";
renderChart(true);
assert(chartImage.src === "fingering-charts/Ohmi_Highland_fingering.png?v=charts-20261211", "seven-hole OHMI uses the matching chart");
preset.value = "2";
renderChart(true);
assert(chartImage.src === "fingering-charts/Sackpipa_fingering.png?v=charts-20261211", "accented preset selects its chart");
chartImage.listeners.error();
renderChart(true);
assert(chartLink.hidden && !chartStatus.hidden && element("chart-help").hidden, "failed image reports an error");
preset.value = "3";
renderChart(true);
assert(chartLink.hidden && !chartStatus.hidden && !chartImage.src, "unknown preset clears the previous chart");
preset.value = "0";
renderChart(true);
assert(!chartLink.hidden, "chart loads again after changing selection");
renderChart(false);
assert(chartLink.hidden && !chartImage.src, "disconnect clears the chart");

names = ["OHMI Highland (7-hole)"];
deviceState = {active: 0};
output = teensy;
inputId = "input";
busy = false;
speakerOn = false;
lastTouchReply = Date.now();
pollTouches();
assert(messages[messages.length - 1].data[6] === TOUCH_GET, "touches are polled when the speaker is off");
receive({target: {id: "input"}, data: [...prefix, TOUCH_GET | 0x40, touchSequence, 0, 0, 0, 0, 64, 1, 0xf7]});
assert(!touchMarkers.hidden && touchMarkers.options.length === 5, "touches are shown without opening a panel");
assert(touchMarkers.options[0].textContent === "T1" && touchMarkers.options[0].classList.values.has("touched"), "thumb touch is highlighted");
assert(touchMarkers.options[1].textContent === "1" && touchMarkers.options[1].classList.values.has("touched"), "first hole touch is highlighted");

const warblInput = {id: "warbl-in", name: "WARBL2", state: "connected"};
midi.inputs.set(warblInput.id, warblInput);
connectionMode.value = "warbl";
port.value = "";
const beforeWarbl = messages.length;
refreshPorts();
assert(port.options.some(option => option.value === "warbl-in"), "WARBL input is listed without an output");
port.value = "warbl-in";
selectDevice(port.value);
assert(deviceState.kind === "warbl" && inputId === "warbl-in" && !output, "WARBL connects input only");
assert(!soundSection.hidden && !speaker.disabled && byId("fingering-section").hidden, "local samples are available without OpenPipe settings");
assert(byId("firmware-tools").hidden && updateSection.hidden, "WARBL never offers OpenPipe firmware updates");
assert(messages.length === beforeWarbl, "WARBL mode sends no configuration requests");
speakerOn = true;
receive({target: {id: "other"}, data: [0x90, 60, 100]});
assert(liveNote === null, "other MIDI inputs are ignored");
receive({target: {id: "warbl-in"}, data: [0x91, 62, 100]});
assert(liveNote === 62 && preview.lastUpdate[2] === 62, "MIDI note plays without transposition");
receive({target: {id: "warbl-in"}, data: [0x91, 64, 100]});
receive({target: {id: "warbl-in"}, data: [0x81, 64, 0]});
assert(liveNote === 62, "releasing a legato note restores the held note");
receive({target: {id: "warbl-in"}, data: [0x91, 62, 0]});
assert(liveNote === null, "zero-velocity note-on stops the note");
receive({target: {id: "warbl-in"}, data: [0x91, 65, 100]});
receive({target: {id: "warbl-in"}, data: [0xb1, 123, 0]});
assert(liveNote === null, "all notes off stops playback");
soundChoice.value = "4";
change(SOUND_APPLY);
assert(soundState.sound === 4 && preview.lastUpdate[1] === 4, "sample changes stay local");
assert(messages.length === beforeWarbl, "sample changes do not write to WARBL");
warblInput.state = "disconnected";
refreshPorts();
assert(!deviceState && !speakerOn && preview.lastUpdate[0] === false, "disconnect stops playback");
connectionMode.value = "openpipe";
midi.sysexEnabled = false;
connectionMode.listeners.change();
assert(!byId("fingering-section").hidden, "switching back restores OpenPipe controls");
assert(!midi && !connect.disabled && ports.hidden, "switching from basic MIDI asks for a new SysEx connection");
`;

new Function(setup + source + "\n" + tests)();
if (typeof print === "function") print("MIDI discovery and fingering chart tests passed");
else console.log("MIDI discovery and fingering chart tests passed");
