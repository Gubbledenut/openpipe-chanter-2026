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
    addEventListener() {}, setAttribute() {},
    replaceChildren(...children) { this.options = children; this.value = children[0]?.value || ""; },
  });
  return elements.get(id);
}
const document = {getElementById: element, createElement: () => element("created"), hidden: false};
const window = {};
const tr = text => text;
class Option { constructor(text, value) { this.text = text; this.value = value; } }
class ChanterPreview { update() {} }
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
`;

new Function(setup + source + "\n" + tests)();
if (typeof print === "function") print("MIDI discovery tests passed");
else console.log("MIDI discovery tests passed");
