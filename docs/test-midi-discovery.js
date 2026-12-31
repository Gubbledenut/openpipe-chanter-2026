// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
// Run with JavaScriptCore's jsc or Node.js from the repository root.
const source = typeof readFile === "function"
  ? readFile("docs/configurator.js")
  : require("fs").readFileSync("docs/configurator.js", "utf8");
const pageSource = typeof readFile === "function"
  ? readFile("docs/index.html")
  : require("fs").readFileSync("docs/index.html", "utf8");

// The mock DOM creates missing nodes automatically. Check real HTML before using it.
const ids = [...pageSource.matchAll(/\bid="([^"]+)"/g)].map(match=>match[1]);
for (const [,fn,key] of source.matchAll(/\b(pc|byId)\("([^"]+)"\)/g)) {
  const id = (fn==="pc" ? "pc-" : "") + key;
  if (ids.filter(value=>value===id).length!==1) throw new Error("Missing or duplicate control: "+id);
}
const chartExists = filename => {
  const path="docs/fingering-charts/"+filename;
  const svg=typeof readFile==="function" ? readFile(path) : require("fs").readFileSync(path,"utf8");
  return svg.includes('id="fingering-1"') && svg.includes(">Either</text>");
};
const recorderImages = ["Picocorder_V8","Teensycorder_Original","Teensycorder_single"].map(name=>{
  const path="docs/fingering-charts/"+name+"_fingering.svg";
  return typeof readFile==="function" ? readFile(path) : require("fs").readFileSync(path,"utf8");
});

for (const [,file] of source.matchAll(/"([A-Z][A-Za-z0-9_]+[.]svg)"/g)) {
  if (!chartExists(file)) throw new Error("Missing chart or legend "+file);
}
const liveTables = typeof readFile === "function" ? readFile("docs/live-fingerings.js")
  : require("fs").readFileSync("docs/live-fingerings.js","utf8");
const setup = `
const elements = new Map();
function element(id) {
  if (!elements.has(id)) elements.set(id, {
    value: "", hidden: false, disabled: false, open: false, options: [],
    parentElement: {}, style: {}, classList: {toggle() {}},
    listeners: {}, attributes: {},
    addEventListener(type, fn) { this.listeners[type] = fn; },
    setAttribute(name, value) { this.attributes[name] = String(value); },
    getAttribute(name) { return this[name] ?? null; },
    removeAttribute(name) { delete this[name]; },
    appendChild(child) { this.options.push(child); },
    replaceChildren(...children) { this.options = children; this.value = children[0]?.value || ""; },
  });
  return elements.get(id);
}
const document = {getElementById: element, createElement: () => ({style:{},
  children: [], appendChild(child) { this.children.push(child); },
  classList: {
    values: new Set(),
    toggle(name, enabled) { if (enabled) this.values.add(name); else this.values.delete(name); },
  },
  setAttribute() {},
}), hidden: false};
const window = {};
const tr = text => text;
class Option { constructor(text, value) { this.text = text; this.value = value; } }
class ChanterPreview { update(...args) { this.lastUpdate = args; } }
let timerId = 0;
const timers = new Map();
function setTimeout(fn,ms) { const id = ++timerId; timers.set(id, fn); timeoutMs.set(id,ms); return id; }
const timeoutMs = new Map();
function clearTimeout(id) { timers.delete(id); }
function setInterval() {}
`;

const tests = `
{
  const mapping={name:"GAITA GALEGA",rows:[
    {note:84,patterns:[0x800000f0,0x802000f0]}, {note:94,patterns:[0x803c00ff]}]};
  for (const patch of [11,12,14,15,16]) {
    const columns=chartPatterns(mapping,[26,3,patch]);
    for (let lower=0;lower<16;lower++) {
      const hits=chartMatches(columns,0x420|lower);
      assert(hits.length===1 && hits[0].note===(patch>=15?84:94),"Gaita hole 2 by version");
    }
    assert(chartMatches(columns,0x43c)[0]?.note===(patch>=15?94:undefined),"Gaita replacement Bb6");
  }
  const ga = {name:"GAITA GALEGA",rows:[{note:77,patterns:[0x80f000f8,0x80f600fe]}]};
  names=[ga.name];
  for(const variantId of [1,3,14]){
    assert(supportsPads({variantId,versionParts:[26,3,28]}),"Calibration supported");
    assert(!supportsPads({variantId,versionParts:[26,3,27]}),"Earlier firmware hidden");
  }
  for(const variantId of [0,2,7,8,15])
    assert(!supportsPads({variantId,versionParts:[26,3,28]}),"Other boards unchanged");
  assert(padMapping("OHMI HIGHLAND",0).map(r=>r.pin).join()==="9,4,2,1,5","Legacy 4 hole");
  assert(padMapping("OHMI HIGHLAND (7-HOLE)",0).map(r=>r.pin).join()==="9,10,6,7,4","Legacy 7 hole OHMI");
  assert(padMapping("OHMI HIGHLAND",1).map(r=>r.pin).join()==="0,1,2,3,4","Sequential 4 hole");
  deviceState={active:0,variantId:14,versionParts:[26,3,28]};
  renderPads(true);
  assert(!padPanel.hidden,"Sensor panel visible");
  const padData=[...prefix,88,padSeq,0,0,0,13,0,...Array(24).fill(1),...Array.from({length:12},(_,i)=>i),247];
  updatePads(padData,false);
  assert(padRows.length===9 && padRows[0].reading.textContent==="9" && padRows[8].pin===5,"Legacy meters");
  padRows[1].Touch.value="10";
  updatePads(padData,false);
  assert(padRows[1].Touch.value==="10","Meter updates preserve edits");
  padData[12]=1;updatePads(padData,false);
  assert(padRows.map(r=>r.pin).join()==="0,1,2,3,4,5,6,7,8","Switches excluded");
  renderPads(false);
  assert(padPanel.hidden && !padPairs,"Disconnect clears settings");
  preview.fingerings=[ga];
  deviceState={active:0,versionParts:[26,3,14]};
  buildLiveChart(true);
  const countHits=()=>chartColumns.filter(p=>p.node.classList.values.has("matching")).length;
  for (const mask of [0xf6,0xf7,0x4f6,0x4f7]) {
    highlightChart(mask);
    assert(countHits()===2,"Both overlapping F5 columns must light up");
  }
  preview.samples={tonics:{[ga.name]:69}};
  soundState={tonic:71};
  liveNote=77;
  renderLive();
  buildLiveChart(true);
  assert(element("live-sounding").innerHTML.includes("G5 · Sol") && element("live-sounding").innerHTML.includes("Drone B2"),"Transposed fixed do and drone");
  assert(element("live-sounding").innerHTML.includes(miniStaff(79)) && !element("live-sounding").innerHTML.includes(miniStaff(47)),"Only melody on staff");
  assert(pitchNames(62)==="D4 · Re4","Matching octave labels");
  showSoundingPitch("live",null,50);
  assert(!element("live-sounding").innerHTML.includes("<svg") && element("live-sounding").innerHTML.includes("Drone D3 · Re3"),"Text-only drone at rest");
  renderLive();
  assert(countHits()===2 && chartColumns.every(p=>chartPitch(p)==="G5") &&
    element("live-match").textContent==="G5  ·  G5" && preview.lastUpdate[2]===79,
    "Applied tonic shifts playback and both held fingering labels together");
  soundState.tonic=57;
  buildLiveChart(true);
  assert(element("live-match").textContent==="F4  ·  F4","Downward octave follows absolute tonic");
  soundState.tonic=69;
  buildLiveChart(true);
  assert(chartColumns.every(p=>chartPitch(p)==="F5") && countHits()===2,
    "Default tonic restores labels without losing matches");
  soundState=preview.samples=undefined;
  liveNote=null;
  highlightChart(0xf0);
  assert(countHits()===1,"Only the general F5 pattern matches");
  highlightChart(undefined);
  assert(countHits()===0,"Timeout clears stale highlights");
  buildLiveChart(false);
  assert(element("live-chart").hidden,"Disconnect hides the chart");
  deviceState=undefined;
  preview.fingerings=undefined;
  ${liveTables}
  for (const patch of [11,17]) {
    deviceState={active:0,versionParts:[26,3,patch]};
    buildLiveChart(true);
    preset.value="0";
    renderChart(true);
    assert(element("chanter-layout").options.includes(element("chart-section")),"Multi-row Gaita spans the full layout");
    assert(!element("live-grid").hidden && !chartLink.hidden && !element("live-chart").hidden,"Only live chart plus SVG link");
    names.push("GAITA ASTURIANA");
    preset.value="1";renderChart(true);
    assert(element("live-grid").hidden && element("live-chart").hidden,"Preview replaces live chart");
    names.pop();preset.value="0";renderChart(true);
    highlightChart(0x420);
    assert(!element("live-chart").hidden && countHits()===1 &&
      chartMatches(chartColumns,0x420)[0].note===(patch===11?94:84),"Live Gaita without browser audio");
    buildLiveChart(false);
  }
  names=["Single Hole Recorder"];
  deviceState={active:0,versionParts:[26,3,22]};
  buildLiveChart(true);
  renderChart(true);
  assert(chartColumns.length===30 && chartImage.src.includes("OpenPipe_Single_Hole_Recorder.svg"),
    "Single Hole Recorder uses the eight-pad chanter chart");
  for (let mask=0; mask<256; ++mask) {
    const hits=chartMatches(chartColumns,mask);
    assert(hits.length<=1 && hits[0]===chartMatches(chartColumns,mask|1024)[0],
      "Single Hole Recorder has no clashes and ignores T2");
  }
  highlightChart(0x60);
  assert(countHits()===1 && chartMatches(chartColumns,0x60)[0].note===81,"Open thumb 12 gives A5");
  buildLiveChart(false);
  for (const variantId of [1,3,14]) {
    deviceState={active:0,variantId,versionParts:[26,3,24]};
    buildLiveChart(true);
    renderChart(true);
    assert(chartColumns.length===37 && chartImage.src.includes("OpenPipe_Single_Hole_Bell.svg"),"T2 bell chart");
    for(let touch=0;touch<256;++touch){
      for(const mask of [touch,touch|1024])assert(chartMatches(chartColumns,mask).length<=1,"No bell conflicts");
    }
    assert(chartMatches(chartColumns,255)[0].note===60 && chartMatches(chartColumns,1279)[0].note===59,"Bell lowers C4 to B3");
    buildLiveChart(false);
  }
  names=["Single Hole Recorder"];
  for (const variantId of [0,1,3,14,15]) {
    deviceState={active:0,variantId,versionParts:[26,3,26]};
    buildLiveChart(true);
    renderChart(true);
    assert(chartColumns.length===39 && chartImage.src.includes("OpenPipe_Optional_Bell.svg"),"Optional bell chart");
    let added=0;
    for(let touch=0; touch<256; ++touch){
      const open=chartMatches(chartColumns,touch);
      const closed=chartMatches(chartColumns,touch|1024);
      const special=bellNotes.find(r=>r.patterns.some(p=>((touch|1024)&p&65535)===((p>>>16)&32767)));
      assert(open.length<=1 && closed.length<=1 && closed[0]?.note===(special?.note??open[0]?.note),"Bell priority");
      if(closed.length && !special)added++;
    }
    assert(added===60,"All safe bell alternatives");
    buildLiveChart(false);
  }
  names=["Soprano Recorder (Single Holes)"];
  deviceState={active:0,versionParts:[26,3,11]};
  buildLiveChart(true);
  renderChart(true);
  assert(chartImage.src.includes("Soprano_Recorder_Single_Holes_fingering.svg") &&
    chartMatches(chartColumns,0x4ff)[0].note===72,"Older firmware keeps soprano C5");
  buildLiveChart(false);
  delete window.openPipeFingerings;
  deviceState=undefined;
  names=[];
}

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
const pico2w = makeOutput("pico2w", "Pico 2 W");
const nrf = makeOutput("nrf", "XIAO nRF52840 Plus");
midi = {outputs: new Map([[keyboard.id, keyboard], [teensy.id, teensy], [xiao.id, xiao],
                          [pico2w.id, pico2w], [nrf.id, nrf]]),
        inputs: new Map([["input", {}]])};
refreshPorts();
assert(messages[0].id === "keyboard" && messages[0].data[6] === GET, "first probe is read-only");
timers.get(identification.timer)();
assert(messages[1].id === "teensy", "scanner continues past an unrelated device");
const wrong = reply(identification.sequence, 2);
wrong[8] = 1;
receive({data: wrong, target: {id: "input"}});
assert(!identifiedPorts.has("teensy"), "reject unsuccessful responses");
const teensy11 = reply(identification.sequence, 2);
teensy11[15] = 11;
receive({data: teensy11, target: {id: "input"}});
assert(port.options[1].text === "Keyboard", "unrelated MIDI device remains unchanged");
assert(port.options[2].text === "OpenPipe2026" && port.options[2].value === "teensy", "verified device keeps its port ID");
assert(messages[2].id === "xiao", "scanner checks the next output");
receive({data: reply(identification.sequence, 3), target: {id: "input"}});
assert(identification.id === "pico2w", "scanner probes Pico 2 W");
receive({data: reply(identification.sequence, 10), target: {id: "input"}});
receive({data: reply(identification.sequence, 12), target: {id: "input"}});
assert(!identifiedPorts.has("pico2w"), "reserved board identities are rejected");
const wrongPicoMode = reply(identification.sequence, 11);
wrongPicoMode[16] = 77;
receive({data: wrongPicoMode, target: {id: "input"}});
assert(!identifiedPorts.has("pico2w"), "reject Pico responses with the wrong firmware mode");
receive({data: reply(identification.sequence, 11), target: {id: "input"}});
assert(identifiedPorts.has("pico2w") && identification.id === "nrf", "Pico audio firmware is identified");
receive({data: reply(identification.sequence, 13), target: {id: "input"}});
assert(identifiedPorts.has("nrf"), "nRF MIDI firmware is identified");
midi.outputs.delete("pico2w");
midi.outputs.delete("nrf");
refreshPorts();
assert(port.options[2].text === "OpenPipe2026 (1)" && port.options[3].text === "OpenPipe2026 (2)", "multiple chanters remain distinguishable");
assert(boardName(2) === "PJRC Teensy 4.0" && boardName(3) === "Seeed Studio XIAO RP2040", "board details are unchanged");
assert(boardName(11) === "Raspberry Pi Pico 2 W" && boardName(13) === "Seeed XIAO nRF52840 Plus" &&
  hasAudio(11) && !hasAudio(13), "additional boards have the correct names and audio modes");
assert(pageSource.includes("<span data-i18n>Six-finger tonic</span>"),
  "the tonic control explicitly identifies the six-finger tonic");
assert(!/firmware-tools|download-firmware|enter-update/.test(pageSource), "Configurator has no firmware updater");
let capabilityState;
pending = {command: GET, argument: 5, id: 53, timer: 0,
  resolve: state => { capabilityState = state; }, reject: error => { throw error; }};
inputId = "input";
receive({target: {id: "input"}, data: [...prefix, GET | 0x40, 53, 0, 0, NONE, 15, 3,
  26, 3, 14, 65, 1, 2, 1, 0xf7]});
assert(!pending && capabilityState.breathSupported &&
  capabilityState.versionLabel === "A26.3.14" && capabilityState.audioStatus === 2,
  "GET capability metadata enables breath support without corrupting firmware version parsing");
// Preserve MIDI discovery and the original Gaita chart on deployed 26.3.11 Teensys.
for (const id of [0, 2, 4, 5, 6, 7, 8]) {
  let legacy;
  pending = {command: GET, argument: 3, id: 55, timer: 0,
    resolve: state => { legacy = state; }, reject: error => { throw error; }};
  const packet = reply(55, id);
  packet[15] = 11;
  packet[18] = hasAudio(id) ? 2 : 0;
  receive({target: {id: "input"}, data: packet});
  assert(legacy && legacy.variantId === id && shortGaita(legacy.versionParts) &&
    !supportsLatency(legacy), "Teensy 26.3.11 keeps its historical Gaita chart and controls");
}
let capabilityBreathState;
deviceState = {variantId: 3, breathSupported: true};
pending = {command: BREATH_GET, id: 54, timer: 0,
  resolve: state => { capabilityBreathState = state; }, reject: error => { throw error; }};
receive({target: {id: "input"}, data: [...prefix, BREATH_GET | 0x40, 54, 0, 0, NONE, 13, 1, 1, 0xf7]});
assert(!pending && capabilityBreathState.breathMode === 1 &&
  capabilityBreathState.savedBreathMode === 1,
  "XIAO breath replies support persisted modes");
for (const variant of [0, 2, 7, 8, 3, 9, 11, 13, 14, 15]) {
  for (const patch of [11, 16]) {
    let parsed;
    pending = {command: GET, argument: 5, id: 60, timer: 0,
      resolve: state => { parsed = state; }, reject: error => { throw error; }};
    const frame = reply(60, variant);
    frame[15] = patch;
    if (patch === 16) frame.splice(-1, 0, 1);
    receive({target: {id: "input"}, data: frame});
    assert(parsed && supportsLatency(parsed) === (patch === 16 && ![11,13].includes(variant)),
      "Latency is restricted to updated boards");
  }
}
assert(boardName(15)==="OpenPipe Pico 2W" && !hasAudio(15),"Wireless chanter uses browser audio");
let timingState;
pending = {command: LATENCY, id: 61, timer: 0, resolve: state => { timingState = state; }};
receive({target: {id: "input"}, data: [...prefix, LATENCY | 0x40, 61, 0, 0, NONE, 13, 2, 30, 0xf7]});
assert(timingState.latency === 2 && timingState.hold === 30, "Latency readback");
let legacyCapabilityState;
pending = {command: GET, argument: 5, id: 55, timer: 0,
  resolve: state => { legacyCapabilityState = state; }, reject: error => { throw error; }};
receive({target: {id: "input"}, data: reply(55, 2)});
assert(!pending && !legacyCapabilityState.breathSupported,
  "boards without the capability extension remain unsupported");
assert(hasAudio(14) && isEsp32(14) && boardName(14) === "Waveshare ESP32-S3-Zero" &&
  !pageSource.includes("download-choice"), "breath firmware is identified without offering a download");
assert(shouldRetryAudioStatus({variantId: 9, audioStatus: 1}), "retry ESP32 audio detection during startup");
assert(shouldRetryAudioStatus({variantId: 3, audioStatus: 1}), "retain XIAO audio detection retry");
assert(shouldRetryAudioStatus({variantId: 11, audioStatus: 1}), "retry Pico audio detection during startup");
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
assert(staffPosition(60) === 82 && staffPosition(64) === 72 && staffPosition(71) === 52 &&
  staffPosition(77) === 32 && staffPosition(72) === 47, "treble staff places notes on the correct lines and spaces");
renderStaff(60);
assert(element("staff-ledgers").attributes.d === "M82 82h32" &&
  element("staff-notehead").attributes.cy === "82", "middle C uses a ledger line");
renderStaff(63);
assert(element("staff-accidental").textContent === "♭" && element("staff-notehead").attributes.cy === "72",
  "E-flat uses the E line and a flat sign");
renderStaff(61);
assert(element("staff-accidental").textContent === "♯" && element("staff-notehead").attributes.cy === "82",
  "C-sharp uses the C line and a sharp sign");
renderStaff(84);
assert(element("staff-ledgers").attributes.d === "M82 22h32 M82 12h32",
  "high C includes both upper ledger lines");
for (let note = 0; note < 128; note++) {
  renderStaff(note);
  const [, top, , height] = element("live-staff").attributes.viewBox.split(" ").map(Number);
  assert(staffPosition(note) > top && staffPosition(note) < top + height,
    "every MIDI note remains within the staff view");
}
renderStaff(null);
assert(element("staff-note").attributes.visibility === "hidden", "note-off hides the note");
names = ["Great Highland Bagpipe"];
deviceState = {active: 0};
soundState = {tonic: 72};
preview.samples = {tonics: {"GREAT HIGHLAND BAGPIPE": 69}};
inputId = "staff-input";
receive({target: {id: inputId}, data: [0x90, 69, 100]});
assert(element("live-note").textContent === "C5 · Do5" && element("staff-notehead").attributes.cy === "82" &&
  preview.lastUpdate[2] === 72, "C5 sounds and reads as C5 while the staff shows middle C");
receive({target: {id: inputId}, data: [0x80, 69, 0]});
assert(element("staff-note").attributes.visibility === "hidden", "MIDI note-off clears the staff");
for (const tonic of [48, 60, 72, 84]) {
  soundState.tonic = tonic;
  liveNote = 69;
  renderLive();
  assert(element("staff-notehead").attributes.cy === "82" &&
    element("live-note").textContent === noteLabel(tonic) && preview.lastUpdate[2] === tonic,
    "C tonics share middle C on the staff without changing sound or note name");
}
for (const tonic of [50, 62, 74, 86]) {
  soundState.tonic = tonic;
  liveNote = 69;
  renderLive();
  assert(element("staff-notehead").attributes.cy === "77" &&
    element("live-note").textContent === noteLabel(tonic) && preview.lastUpdate[2] === tonic,
    "D tonics share D4 on the staff without changing sound or note name");
}
soundState.tonic = 72;
liveNote = 68;
renderLive();
assert(element("staff-notehead").attributes.cy === "87" && element("live-note").textContent === "B4 · Si4",
  "notes below the tonic retain their interval across the octave boundary");
renderStaff(-1);
assert(element("staff-accidental").textContent === "" &&
  element("staff-notehead").attributes.cy !== "NaN", "notation handles transposed notes below MIDI zero");
liveNote = null;
names = ["OHMI Highland", "OHMI Highland (7-hole)", "Säckpipa", "Unknown"];
preset.value = "0";
renderChart(true);
assert(!chartLink.hidden && chartImage.src === "fingering-charts/Ohmi_Highland_fingering.svg?v=26.2.57", "original OHMI chart is shown");
preset.value = "1";
renderChart(true);
assert(chartImage.src === "fingering-charts/Ohmi_Highland_7_Hole_fingering.svg?v=26.2.57", "seven-hole OHMI uses the matching chart");
preset.value = "2";
renderChart(true);
assert(chartImage.src === "fingering-charts/Sackpipa_fingering.svg?v=26.2.57", "accented preset selects its chart");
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

assert(fingeringLabel("OHMI HIGHLAND")==="4-hole Highland" && fingeringKey("4-hole Highland")==="OHMI HIGHLAND","Four-hole display name retains firmware mapping");
names = ["4-hole Highland", "OHMI Highland (7-hole)", "Gaita Galega"];
deviceState = {active: 2, layout: 0};
updateFingeringChoices();
assert(preset.options.some(option => option.value === "1") && !preset.options.some(option => option.value === "0"),
  "standard layout includes seven-hole OHMI but excludes original OHMI");
deviceState = {active: 0, layout: 1};
updateFingeringChoices();
assert(preset.options.length === 1 && preset.options[0].value === "0", "OHMI layout allows original OHMI only");
deviceState.layout = NONE;
updateFingeringChoices();
assert(preset.options.length === 3, "legacy devices preserve the existing list until a layout is saved");
let layoutResponse;
pending = {command: LAYOUT_GET, id: 17, timer: 0, resolve(value) { layoutResponse = value; }, reject() {}};
receive({target: {id: "input"}, data: [...prefix, LAYOUT_GET | 0x40, 17, 0, 0, 0, 3, 1, 0xf7]});
assert(layoutResponse.layout === 1 && layoutResponse.active === 0, "layout replies are decoded");
let soundResponse;
pending = {command: SOUND_GET, id: 18, timer: 0, resolve(value) { soundResponse = value; }, reject() {}};
receive({target: {id: "input"}, data: [...prefix, SOUND_GET | 0x40, 18, 0, 0, 0, 3, 3, 8, 0, NONE, 72, 43, 43, 0xf7]});
assert(soundResponse.tonic === 72 && soundResponse.selectedDrone === 43 && soundResponse.drone === 43,
  "new audio status reports independent drone tuning");
pending = {command: SOUND_GET, id: 19, timer: 0, resolve(value) { soundResponse = value; }, reject() {}};
receive({target: {id: "input"}, data: [...prefix, SOUND_GET | 0x40, 19, 0, 0, 0, 3, 3, 8, 0, NONE, 72, 0xf7]});
assert(soundResponse.tonic === 72 && soundResponse.selectedDrone === undefined,
  "older tonic-only audio status remains compatible");
for (const [variant, audioStatus] of [[11, 2], [13, 0]]) {
  let state;
  pending = {command: GET, id: 20, timer: 0, resolve(value) { state = value; }, reject() {}};
  const data = reply(20, variant);
  data[18] = audioStatus;
  receive({target: {id: "input"}, data});
  assert(state?.variantId === variant, "additional board GET response is decoded");
  deviceState = state;
  render();
  assert(element("board-model").textContent === boardName(variant) &&
    element("midi-mode").textContent === (variant === 11 ? "MIDI + audio" : "MIDI"),
    "additional board displays its real mode");
  assert(!pageSource.includes("update-section") &&
    element("firmware-version").textContent === "Firmware {version}",
    "additional board offers no unrelated download or update status");
}
soundState = {mask: 1 << 8, sound: 8, tonic: 72, selectedTonic: NONE};
deviceState = {active: 0, layout: 1, variantId: 3, versionLabel: "A26.3.11", versionParts: [26, 3, 11]};
updateSoundChoices();
render();
assert(soundChoice.options[0].text === "Traverso" && element("sound-current").textContent === "Traverso",
  "new audio firmware calls bank 8 Traverso in both the selector and active sound");
for (const version of [[26, 4, 0], [27, 0, 0]]) {
  deviceState.versionParts = version;
  assert(soundName(8) === "Traverso", "later firmware keeps the Traverso label");
}
deviceState.versionParts = [26, 3, 10];
soundState.mask |= 1 << 3;
updateSoundChoices();
render();
assert(!soundChoice.options.some(option => option.text === "Sine Wave") &&
  soundChoice.value === "3" && element("sound-current").textContent === "Sine Wave",
  "older audio firmware hides Sine Wave from the list but labels an active Sine Wave correctly");
assert(!element("apply-sound").disabled, "an older board can switch away from its active Sine Wave");
deviceState.versionParts = [26, 3, 11];
soundState.browserOnly = true;
soundState.mask = 1 << 8;
updateSoundChoices();
render();
assert(soundChoice.options[0].text === "Traverso" && element("sound-current").textContent === "Traverso" &&
  preview.lastUpdate[6] === true, "browser-only playback selects and labels Traverso");
deviceState.versionParts = [26, 3, 10];
updateSoundChoices();
render();
assert(soundChoice.options[0].text === "Traverso" && preview.lastUpdate[6] === true,
  "browser-only playback uses Traverso independently of firmware version");
soundState = {mask: 8, sound: 3, tonic: 72, selectedTonic: NONE};
deviceState = {active: 0, layout: 1, variantId: 2, versionLabel: "A26.3.9", versionParts: [26, 3, 9]};
render();
assert(element("drone-controls").hidden && !element("drone-unavailable").hidden,
  "old board firmware does not offer a nonfunctional drone control");
soundState.selectedDrone = NONE;
render();
assert(!element("drone-controls").hidden && element("drone-unavailable").hidden,
  "new board firmware enables independent drone tuning");
{
  const original={...preview}, wasOn=speakerOn, previousGate=latestTouchOn;
  const active=new Set();
  preview.samples={banks:[{drone:[0,1]}]};
  preview.context={currentTime:0};
  preview.playVoice=(_,note)=>{const v={note};v.source=v;active.add(v);return v;};
  preview.stopVoice=v=>active.delete(v);
  speakerOn=latestTouchOn=true;
  chanterMixer.clearDrones();
  renderLive();
  for(const i of [2,3]){
    const note=element("op-note"+i),level=element("op-level"+i),apply=element("op-apply"+i);
    assert(note.value==="" && level.value==="0" && level.disabled,"Optional drone starts empty and silent");
    note.value=String(i===2?50:57);note.onchange();
    assert(!apply.disabled && level.disabled,"Selecting a pitch waits for Apply");
    apply.onclick();
    level.value="23";level.oninput();
  }
  assert([...active].map(v=>v.note).join(",")==="50,57","Two independent browser drones");
  preview.tuneVoice=(source,note)=>{source.note=note;};
  soundState.tonic+=2;renderLive();
  assert([...active].map(v=>v.note).join(",")==="52,59" && element("op-note2").value==="52","Extra drones follow tonic");
  soundState.tonic-=2;renderLive();
  delete preview.tuneVoice;
  element("op-mute2").onclick();
  assert(active.size===1 && [...active][0].note===57,"Mute only one drone");
  element("op-mute2").onclick();
  assert(active.size===2 && element("op-level2").value==="23","Restore independent level");
  latestTouchOn=false;renderLive();
  assert(active.size===0,"Touch release stops both loops");
  latestTouchOn=true;renderLive();
  deviceState.buttonFlags=0;renderLive();
  assert(active.size===0,"Hardware mute stops both loops");
  delete deviceState.buttonFlags;renderLive();
  assert(active.size===2,"Hardware unmute restores both loops");
  element("op-note2").value="";element("op-note2").onchange();element("op-apply2").onclick();
  assert(active.size===1 && element("op-level2").value==="0","Clear assigned pitch");
  chanterMixer.clearDrones();
  assert(active.size===0,"Clear all extra drones on device change");
  for(const k of Object.keys(preview))delete preview[k];
  Object.assign(preview,original);
  speakerOn=wasOn;latestTouchOn=previousGate;
}
names = ["Gaita Galega", "OHMI Highland"];
deviceState = {active: 0, breathMode: 0, variantId: 14, versionLabel: "A26.3.13", versionParts: [26, 3, 13]};
element("breath-choice").value = "0";
render();
assert(!element("breath-controls").hidden && element("apply-breath").disabled,
  "breath firmware exposes the selector for Gaita Galega");
assert(element("save-breath").hidden, "older firmware does not offer activation persistence");
element("breath-choice").value = "1";
render();
assert(!element("apply-breath").disabled, "the breath selection can be applied");
deviceState.active = 1;
render();
assert(element("breath-controls").hidden, "older breath firmware limits the selector to Gaita Galega");
deviceState.versionParts = [26, 3, 14];
render();
assert(!element("breath-controls").hidden, "new breath firmware exposes the selector for OHMI");
deviceState.layout = 0;
deviceState.layoutSaved = false;
element("layout-choice").value = "0";
render();
assert(!element("save-layout").disabled, "an inferred layout may be explicitly saved");
assert(element("layout-status").textContent.includes("inferred"), "inferred layout is not described as saved");
deviceState.layoutSaved = true;
render();
assert(element("save-layout").disabled, "an unchanged saved layout does not need saving again");
deviceState.active = 0;
deviceState.variantId = 9;
render();
assert(element("breath-controls").hidden, "standard ESP32 firmware does not expose breath mode");
let breathResponse;
pending = {command: BREATH_GET, id: 42, timer: setTimeout(() => {}),
  resolve: state => { breathResponse = state; }, reject: error => { throw error; }};
inputId = "input";
receive({target: {id: "input"}, data: [...prefix, BREATH_GET | 0x40, 42, 0, 0, NONE, 13, 2, 0xf7]});
assert(pending && breathResponse === undefined, "invalid breath state is rejected");
receive({target: {id: "input"}, data: [...prefix, BREATH_GET | 0x40, 42, 0, 0, NONE, 13, 1, 0xf7]});
assert(!pending && breathResponse.breathMode === 1, "breath state is parsed from the identified firmware");
deviceState.variantId = 14;
pending = {command: BREATH_GET, id: 45, timer: 0,
  resolve: state => { breathResponse = state; }, reject: error => { throw error; }};
receive({target: {id: "input"}, data: [...prefix, BREATH_GET | 0x40, 45, 0, 0, NONE, 13, 1, NONE, 0xf7]});
assert(!pending && breathResponse.breathMode === 1 && breathResponse.savedBreathMode === NONE,
  "extended reply advertises persistence without a saved mode");
deviceState = {...deviceState, ...breathResponse};
element("breath-choice").value = "1";
render();
assert(!element("save-breath").hidden && !element("save-breath").disabled,
  "current activation can be saved when persistence is available");
element("breath-choice").value = "0";
render();
assert(element("save-breath").disabled, "unapplied choice cannot be saved");
deviceState.savedBreathMode = 1;
element("breath-choice").value = "1";
render();
assert(element("save-breath").disabled, "already saved activation does not need saving again");
assert(element("op-range").hidden,"Legacy activation has no range controls");
{
 const previous=deviceState;
 let range;
 pending={command:BREATH_GET,argument:1,id:55,timer:0,resolve:s=>{range=s},reject:e=>{throw e}};
 const data=[...prefix,BREATH_GET|64,55,0,0,NONE,13,1,1,2,44,0,121,6,247];
 receive({target:{id:"input"},data});
 assert(range.breathLow===44 && range.breathHigh===889 && range.sensorType===2,"Read both thresholds");
 deviceState={...deviceState,...range};
 render();
 assert(!element("op-range").hidden,"Calibrated firmware shows range controls");
 element("op-range-reset").listeners.click();
 assert(element("op-high").value==="889","Restore XGZ defaults");
 setBreathFields(50,50);
 sendBreathRange(RANGE_SAVE);
 assert(!pending && !busy,"Reject equal thresholds locally");
 receive({target:{id:"input"},data:[...prefix,TOUCH_GET|64,touchSequence,0,0,NONE,13,0,0,2,12,2,247]});
 assert(element("op-pressure").textContent==="268 mV","Live pressure above rest");
 assert(element("op-function").hidden,"Legacy chanters hide the function panel");
 deviceState={...deviceState,variantId:14,versionParts:[26,3,19],count:13};
 for (const variantId of [1,3]) {
   assert(supportsButton({variantId,versionParts:[26,3,21]}),"XIAO button");
   assert(!supportsButton({variantId,versionParts:[26,3,20]}),"Legacy XIAO");
 }
 const oldSound=soundState;
 soundState={browserOnly:true,sound:4,mask:0x1f8,tonic:60};
 pollTouches();
 assert(messages.at(-1).data[8]===2,"ESP32 requests button state");
 const fnFrame=[...prefix,TOUCH_GET|64,touchSequence,0,0,NONE,13,0,0,2,12,2,1,2,3,16,17,18,1,NONE,0,64,247];
 const feedFn=()=>receive({target:{id:"input"},data:fnFrame});
 feedFn();
 assert(!element("op-function").hidden && !element("op-function").open,"Function panel initially collapsed");
 assert(fnSlots.every((slot,i)=>slot.action.options.length===12 && slot.action.value===String(i+1)),"All actions and defaults");
 fnSlots[0].action.value="10";fnSlots[0].refresh();fnSlots[0].cc.value="2";
 writeButton(FN_SAVE);assert(!busy && !pending,"CC2 reserved");
 droneLevel.value="63";
 fnFrame[23]=0;fnFrame[25]=5;fnFrame[26]=65;feedFn();
 assert(fnSlots[0].action.value==="10" && soundState.sound===3 && deviceState.buttonShift===1 &&
    preview.lastUpdate[5]===0,"Button polls preserve edits, step back one bank, mute drone and transpose");
 assert(element("drone-level-label").textContent==="Drone muted" && droneLevel.disabled &&
   droneLevelValue.textContent==="0%" && droneLevel.value==="0","Mute zeroes displayed level");
 fnFrame[23]=1;feedFn();
 assert(element("drone-level-label").textContent==="Drone level" && !droneLevel.disabled &&
   droneLevelValue.textContent==="63%" && preview.lastUpdate[5]===63,"Unmute restores level");
 fnSlots[0].cc.value="42";
 writeButton(FN_SAVE);
 assert(messages.at(-1).data.slice(8).join(",")==="10,2,3,42,17,18,247","Save all gestures and CC numbers");
 clearTimeout(pending.timer);pending=undefined;busy=false;
 deviceState.versionParts=[26,3,24];
 pollTouches();
 assert(messages.at(-1).data[8]===3,"Request sequential switch assignments");
 const three=[...fnFrame.slice(0,27),2,4,7,19,20,21,5,6,0,22,23,24,247];
 three[7]=touchSequence;
 receive({target:{id:"input"},data:three});
 assert(!element("fn-choose").hidden && deviceState.switchValues.length===3,"Three switches visible");
 element("fn-select").value="2";
 element("fn-select").listeners.change();
 assert(fnSlots[0].action.value==="5","SW3 defaults");
 writeButton(FN_SAVE);
 assert(messages.at(-1).data.slice(8).join(",")==="2,5,6,0,22,23,24,247","Save only SW3");
 clearTimeout(pending.timer);pending=undefined;busy=false;
 deviceState.versionParts=[26,3,25];
 deviceState.buttonValues=null;
 pollTouches();
 assert(messages.at(-1).data[8]===4,"Poll press flags and levels");
 const live=[...three.slice(0,39),61,35,50,247];
 live[7]=touchSequence;
 receive({target:{id:"input"},data:live});
 assert(element("fn-live-0").textContent==="SW1 · Pressed" && element("fn-live-1").textContent==="SW2" &&
   element("fn-live-2").textContent==="SW3 · Pressed","Simultaneous press indicators");
 assert(element("fn-dac").textContent.includes("35% switch") && fnSlots[0].action.options.length===16,"DAC actions available");
 live[39]=8;
 receive({target:{id:"input"},data:live});
 assert(element("fn-live-0").textContent==="SW1" && element("fn-dac").textContent.includes("50% pot"),"Release and pot feedback");
 fnSlots[0].action.value="14";fnSlots[1].action.value="15";
 writeButton(FN_APPLY);
 assert(messages.at(-1).data.slice(8,11).join(",")==="2,14,15","Assign drone down/up to SW3");
 clearTimeout(pending.timer);pending=undefined;busy=false;
 deviceState.versionParts=[27,0,0];
 const two=[...live.slice(0,33),10,35,50,247];
 receive({target:{id:"input"},data:two});
 assert(deviceState.switchValues.length===2 && element("fn-select").options.length===2 &&
   element("fn-live-2").hidden && element("fn-live-1").textContent==="SW2 · Pressed","Only two enabled buttons");
 deviceState={...deviceState,buttonValues:null,switchValues:null};
 receive({target:{id:"input"},data:[...live.slice(0,17),247]});
 render();
 assert(element("op-function").hidden,"Zero buttons hides Function button");
 soundState=oldSound;
 deviceState=previous;
 render();
}
let saveError;
pending = {command: BREATH_SAVE, id: 46, timer: 0,
  resolve: () => { throw new Error("failed save resolved"); }, reject: error => { saveError = error; }};
receive({target: {id: "input"}, data: [...prefix, BREATH_SAVE | 0x40, 46, 2, 0, NONE, 13, 1, 0, 0xf7]});
assert(saveError.message === "The chanter could not save the activation mode.", "save failure is visible");
pending = {command: LAYOUT_GET, id: 43, timer: 0,
  resolve: state => { layoutResponse = state; }, reject: error => { throw error; }};
receive({target: {id: "input"}, data: [...prefix, LAYOUT_GET | 0x40, 43, 0, 0, NONE, 13, 1, 0, 0xf7]});
assert(!pending && layoutResponse.layout === 1 && layoutResponse.layoutSaved === false,
  "new ESP32 firmware reports an inferred layout without claiming it was saved");
deviceState.versionParts = [26, 3, 13];
pending = {command: LAYOUT_GET, id: 44, timer: 0,
  resolve: state => { layoutResponse = state; }, reject: error => { throw error; }};
receive({target: {id: "input"}, data: [...prefix, LAYOUT_GET | 0x40, 44, 0, 0, NONE, 13, 127, 0xf7]});
assert(!pending && layoutResponse.layout === NONE, "older ESP32 layout replies remain supported");
deviceState.versionParts = [26, 3, 14];
deviceState.active = 1;
deviceState.breathMode = 1;
receive({target: {id: "input"}, data: [0xb0, 2, 20]});
assert(preview.lastUpdate[4] === true, "breath CC2 starts the preview drone");
receive({target: {id: "input"}, data: [0xb0, 2, 0]});
assert(preview.lastUpdate[4] === false, "zero breath CC2 stops the preview drone");
deviceState.breathMode = 0;
latestTouchOn = true;
renderLive();
assert(preview.lastUpdate[4] === true, "touch activation continues to use the T2 state");
{
  const prevSpeaker=speakerOn, priorSound=soundState;
  speakerOn=true; soundState={sound:4,mask:504};
  const midiEvent=(...data)=>receive({target:{id:"input"},data});
  midiEvent(144,69,127);midiEvent(128,69,0);
  const timer=releaseTimer;
  assert(timeoutMs.get(timer)===12 && liveNote===null && preview.lastUpdate[2]===69,"Default delay holds melody only");
  renderLive();midiEvent(128,69,0);
  assert(releaseTimer===timer,"Polls and duplicate note offs do not extend delay");
  midiEvent(144,69,127);
  assert(!timers.has(timer) && preview.lastUpdate[2]===69,"Returning pitch cancels pending release");
  midiEvent(144,69,0);midiEvent(144,71,127);
  assert(releaseTimer===undefined && preview.lastUpdate[2]===71,"New note starts immediately");
  midiEvent(128,71,0);midiEvent(176,123,0);
  assert(releaseTimer===undefined && preview.lastUpdate[2]===null && !preview.lastUpdate[4],"Chanter panic bypasses delay");
  stopDelay.value="50";stopDelay.listeners.input();
  midiEvent(144,72,127);midiEvent(128,72,0);
  assert(timeoutMs.get(releaseTimer)===50,"Maximum delay");
  stopDelay.value="0";stopDelay.listeners.input();
  assert(releaseTimer===undefined && preview.lastUpdate[2]===null,"Turning off flushes release");
  midiEvent(144,72,127);midiEvent(128,72,0);
  assert(releaseTimer===undefined && preview.lastUpdate[2]===null,"Zero restores immediate release");
  stopDelay.value="12";stopDelay.listeners.input();
  speakerOn=prevSpeaker;soundState=priorSound;
}
names = ["Gaita Galega", "OHMI Highland", "Cornemuse du Centre (16 pouces)", "OH 4 C"];
deviceState.layout = 0;
updateFingeringChoices();
assert(!preset.options.some(option => option.value === "2") &&
  preset.options.some(option => option.value === "3"), "Retired presets hidden without renumbering ESP32 choices");
assert(orderedFingerings(["Grande Cornemuse (20 pouces)","Low G Chanter (Seven-Finger Tonic)"],true).length===0,"Obsolete presets excluded");
deviceState.variantId = 3;
updateFingeringChoices();
assert(!preset.options.some(option => option.value === "2" || option.value === "3"),
  "other boards retain their existing fingering choices");
deviceState.breathSupported = true;
updateFingeringChoices();
assert(!preset.options.some(option => option.value === "2" || option.value === "3"),
  "breath capability does not expose additional hidden fingerings on other boards");
`;

const tonicTests = `
return (async () => {
  render = () => {};
  names = ["Great Highland Bagpipe", "Gaita Galega"];
  preview.samples = {tonics: {"GREAT HIGHLAND BAGPIPE": 69, "GAITA GALEGA": 72}};
  deviceState = {active: 0};
  soundState = {browserOnly: true, tonic: 74, selectedTonic: 74};
  preset.value = "1";
  request = async command => {
    assert(command === APPLY, "browser audio must not send a tonic command");
    return {active: 1};
  };
  await change(APPLY);
  assert(soundState.tonic === 72 && soundState.selectedTonic === undefined && tonicChoice.value === "72",
    "changing a fingering resets the browser tonic override");

  soundState = {browserOnly: true, tonic: 74, selectedTonic: 74, selectedDrone: 40};
  await change(DRONE_APPLY, 43);
  renderLive();
  assert(soundState.tonic === 74 && preview.lastUpdate[3] === 43 && droneChoice.value === "43",
    "browser drone changes independently without changing the tonic");
  await change(TONIC_APPLY,76);
  assert(soundState.selectedDrone===45 && droneChoice.value==="45","Browser bass follows tonic");
  await change(TONIC_APPLY, NONE);
  renderLive();
  assert(soundState.tonic === 72 && soundState.selectedDrone === undefined && preview.lastUpdate[3] === 48,
    "reset restores both browser tonic and drone");

  deviceState = {active: 0};
  soundState = {tonic: 74, selectedTonic: 74};
  const calls = [];
  request = async (command, argument) => {
    calls.push([command, argument]);
    return command === APPLY ? {active: 1} : {sound: 3, mask: 8, selectedTonic: NONE, tonic: 72};
  };
  await change(APPLY);
  assert(calls.length === 2 && calls[1][0] === TONIC_APPLY && calls[1][1] === NONE &&
    soundState.tonic === 72 && tonicChoice.value === "72",
    "changing a fingering clears the board tonic override and refreshes the display");

  soundState = {tonic: 74, selectedTonic: 74, selectedDrone: 43};
  request = async (command, argument) => {
    assert(command === TONIC_APPLY && argument === NONE, "reset sends a single atomic board request");
    return {sound: 3, mask: 8, tonic: 72, selectedTonic: NONE};
  };
  await change(TONIC_APPLY, NONE);
  assert(soundState.tonic === 72 && soundState.selectedDrone === NONE && droneChoice.value === "48",
    "reset clears both board tuning overrides");

  request = async (command, argument) => {
    assert(command === DRONE_APPLY && argument === 43, "apply sends the selected drone to the board");
    return {sound: 3, mask: 8, tonic: 72, selectedTonic: NONE, selectedDrone: 43, drone: 43};
  };
  await change(DRONE_APPLY, 43);
  renderLive();
  assert(soundState.tonic === 72 && preview.lastUpdate[3] === 43,
    "board drone response also updates computer playback without changing the tonic");
  request = async (cmd,arg) => cmd===TONIC_APPLY ? {tonic:74} : {selectedDrone:arg};
  await change(TONIC_APPLY,74);
  assert(soundState.selectedDrone===45,"Hardware bass follows tonic");
  request = async () => { throw new Error("offline"); };
  await change(TONIC_APPLY, NONE);
  assert(soundState.selectedDrone === 45 && status.textContent === "offline",
    "a failed reset preserves the displayed drone and reports the error");

  calls.length = 0;
  request = async (command, argument) => {
    calls.push([command, argument]);
    return {sound: 3, mask: 8, selectedTonic: NONE, tonic: 72};
  };
  await updateTonicAfterFingering(1, generation);
  assert(calls.length === 1 && calls[0][0] === SOUND_GET && calls[0][1] === 1,
    "an unchanged fingering keeps its tonic and refreshes the board state");

  deviceState = {active: 0};
  soundState = {tonic: 74, selectedTonic: 74};
  request = async command => {
    if (command === APPLY) return {active: 1};
    throw new Error("offline");
  };
  await change(APPLY);
  assert(status.textContent.includes("Fingering changed, but tonic could not be refreshed"),
    "report a tonic reset failure after the fingering has already changed");
})();
`;

const recorderTests = `
return (async () => {
  function check(ok, reason) { if (!ok) throw new Error(reason); }
  const sent=[];
  const out={id:"rec",state:"connected",name:"Pico",send:d=>sent.push(d)};
  const input={id:"in",state:"connected"};
  midi={outputs:new Map([["rec",out]]),inputs:new Map([["in",input]])};
  const replyPC=(id="in",profile=1)=>{
    const msg=sent[sent.length-1];
    receive({target:{id},data:Uint8Array.from([...prefix,msg[6]|64,msg[7],80,67,9,0,
      profile,5,82,1,26,8,4,30,2,4,8,0,22,1,247])});
  };
  port.value="rec";
  pc("mix").value="66";
  const selection=selectDevice("rec");
  check(pc("panel").hidden && sent[0][6]===GET,"No recorder controls before identification");
  replyPC();
  await selection;
  check(recorderActive && !pc("panel").hidden && !deviceState,"Separate recorder mode");
  pc("panel").listeners.input();
  check(pc("pending").hidden,"No changes on connect");
  pc("touch").value="8";
  pc("panel").listeners.input();
  check(!pc("pending").hidden && pc("pending-text").textContent.includes("touch threshold"),"Edit exposes Apply all");
  pc("touch").value="5";
  pc("panel").listeners.input();
  check(pc("pending").hidden,"Reverting hides Apply all");
  const query=sent[sent.length-1];
  check(query[6]===GET && query[8]===7,"Read version once on recorder connection");
  const versionFrame=(id,seq)=>receive({target:{id},data:Uint8Array.from([...prefix,100,seq,80,67,13,15,11,247])});
  versionFrame("other",query[7]);
  versionFrame("in",(query[7]+1)%128);
  check(pc("firmware").textContent==="Firmware version unavailable","Legacy or unrelated version reply");
  versionFrame("in",query[7]);
  check(pc("firmware").textContent==="Firmware v15.11" && !pc("connection").hidden,"Show recorder identity and controls");
  check(pc("wireless").hidden,"Older firmware hides wireless settings");
  const previousCount=sent.length;
  out.name="PicoRecorder S3 USB";
  recorderVersionSequence=59;
  receive({target:{id:"in"},data:Uint8Array.from([...prefix,100,59,80,67,13,15,16,247])});
  check(pc("firmware").textContent==="Firmware v15.16" && sent.length===previousCount &&
    pc("wireless").hidden && recorderModel(out)===out.name,"ESP32 recorder skips Wi-Fi probe");
  out.name="Pico";
  out.name="Pico 2W Wireless";
  recorderVersionSequence=58;
  receive({target:{id:"in"},data:Uint8Array.from([...prefix,100,58,80,67,13,15,17,247])});
  const jq=sent.find(d=>d[6]===35 && d[8]===74);
  check(jq && pc("joy").hidden,"Require joystick capability");
  const jc=[0,10,100,100,0,1,2,1,2,3,4,16,17,18,19,0,16,0,16];
  receive({target:{id:"in"},data:Uint8Array.from([...prefix,99,jq[7],74,0,...jc,247])});
  check(!pc("joy").hidden && !joy("enable").checked,"Joystick initially disabled");
  joy("enable").checked=true;
  joy("save").listeners.click();
  const jsave=sent.at(-1);
  check(jsave[6]===37 && jsave.length===29 && jsave[9]===1,"Joystick save");
  receive({target:{id:"in"},data:Uint8Array.from([...prefix,101,jsave[7],74,0,...jsave.slice(9,-1),247])});
  check(!motionProbe && pc("motion").hidden,"v15.17 keeps motion hidden");
  const sendMotion=(cmd,id,bytes,status=0)=>receive({target:{id:"in"},data:Uint8Array.from([...prefix,64+cmd,id,77,status,...bytes,247])});
  const imu=[0,1,2,3,50,5,1,2,1,2,1,2,4,120,0,64,0,64,0,64];
  recorderVersionSequence=57;
  receive({target:{id:"in"},data:Uint8Array.from([...prefix,100,57,80,67,13,15,18,247])});
  check(motionProbe,"Pico 15.18 requests MPU capability");
  const jp=joyRequest.id;
  receive({target:{id:"in"},data:Uint8Array.from([...prefix,99,jp,74,0,...jc,247])});
  pollRecorder();
  const mp=sent.at(-1);
  check(mp[6]===40 && mp[8]===77,"Separate motion request");
  sendMotion(40,mp[7],imu,4);
  check(pc("motion").hidden && !pc("joy").hidden,"Missing IMU leaves joystick available");
  motionSend(40);
  sendMotion(40,sent.at(-1)[7],imu);
  check(!pc("motion").hidden && !mo("enable").checked && mo("pitch").value==="1","Motion off by default");
  mo("calibrate").listeners.click();
  imu[0]=16;
  sendMotion(43,sent.at(-1)[7],imu);
  mo("enable").checked=true;
  mo("save").listeners.click();
  const saveMotion=sent.at(-1);
  check(saveMotion.length===24 && saveMotion[6]===42 && saveMotion[9]===1,"Save motion without overwriting device calibration");
  imu[0]=17;
  sendMotion(42,saveMotion[7],imu);
  check(motionCfg[0]===17 && mo("status").textContent.includes("saved"),"Save acknowledged");
  const previousMotionCount=sent.length;
  mo("turn").value="2";mo("apply").listeners.click();
  check(sent.length===previousMotionCount,"Duplicate routes blocked");
  motionLive=46;sendMotion(44,46,[0,64,100,64,0,64,1,0]);
  check(mo("read").textContent.includes("Roll 10.0"),"Live calibrated roll");
  motionSend(40);
  sendMotion(40,sent.at(-1)[7],[...imu,0x29]);
  check(!mo("bno").hidden && mo("model").textContent.includes("BNO055"),"Identify BNO055 at alternate address");
  mo("mode").value="1";
  mo("change").listeners.click();
  check(sent.at(-1)[6]===45 && sent.at(-1)[9]===1,"NDOF selection");
  sendMotion(45,sent.at(-1)[7],[64,...imu.slice(1),0x29]);
  check(!mo("enable").checked,"Mode switch requires recalibration");
  motionLive=47;sendMotion(44,47,[0,64,0,64,100,64,0,0,15,15]);
  check(mo("read").textContent.includes("Heading offset 10.0°") && mo("quality").textContent.includes("Ready"),"Compass status and heading");
  motionReset();
  joystickReset();
  for(const [name,minor,supported] of [["Pico 2W",5,false],["Pico 2W",6,true],
      ["Pico 2W Wireless BLE MIDI",6,true],["PicoRecorder S3",6,false]]){
    out.name=name;
    recorderVersionSequence=55;
    receive({target:{id:"in"},data:Uint8Array.from([...prefix,100,55,80,67,13,16,minor,247])});
    check(sensorProbe===supported && pc("sensors").hidden,"Pico pad support gated until sensor reply "+name);
    motionReset();joystickReset();sensorReset();
  }
  out.name="PicoRecorder nRF";
  for(const minor of [1,2]){
    recorderVersionSequence=55;
    receive({target:{id:"in"},data:Uint8Array.from([...prefix,100,55,80,67,13,16,minor,247])});
    check(sensorProbe===(minor===2) && pc("sensors").hidden,"RF Plus sensor probe gated by version");
    motionReset();joystickReset();
  }
  recorderPoll=undefined;
  pollRecorder();
  check(sent.at(-1)[6]===46 && pc("sensors").hidden,"Require explicit support");
  const sensorFrame=(cmd,id,bytes)=>receive({target:{id:"in"},data:Uint8Array.from([...prefix,64+cmd,id,83,0,...bytes,247])});
  const settingsBytes=[...Array(12).fill(20),1,2,3,5,0];
  sensorFrame(46,sent.at(-1)[7],settingsBytes);
  check(!pc("sensors").hidden && !pc("sensors").open && sensor("release").value==3,"Sensor settings start collapsed");
  sensor("trim2").value=-1;
  sensorSend(48);
  check(sent.at(-1)[6]===48 && sent.at(-1)[11]===19 && sent.at(-1).length===27,"Save biased trim");
  sensorFrame(48,sent.at(-1)[7],settingsBytes);
  sensorLive=45;
  sensorFrame(49,45,[...Array(12).fill(9),...Array(12).fill(5)]);
  check(sensor("level2").textContent==="9 / 5","Live pad levels");
  sensorSend(50);
  check(sent.at(-1)[6]===50 && sensor("fields").disabled,"Wait for recalibration");
  sensorFrame(50,sent.at(-1)[7],settingsBytes);
  check(!sensor("fields").disabled && sensor("status").textContent==="Pads recalibrated.","Calibration completed");
  sensorReset();
  check(pc("sensors").hidden,"Hide on reset");
  out.name="Pico";
  for(const [name,addr] of [["PicoRecorder nRF",0x38],["PicoRecorder nRF",0x39],["PicoRecorder nRF",0x68],["PicoRecorder nRF BLE MIDI",0x28]]){
    out.name=name;
    recorderVersionSequence=56;
    receive({target:{id:"in"},data:Uint8Array.from([...prefix,100,56,80,67,13,15,18,247])});
    check(motionProbe && sent.at(-1)[6]===35 && pc("wireless").hidden,"RF Plus joystick probe without Wi-Fi");
    pollRecorder();
    check(sent.at(-1)[6]===40 && pc("motion").hidden,"Probe motion independently of absent joystick");
    sendMotion(40,sent.at(-1)[7],[68,4,4,0,0,0,0,112,0,...Array(12).fill(0)],4);
    check(!mo("diagnostic").hidden && mo("fields").hidden && mo("report").textContent.includes("0x68 ID 0x70"),"Report wrong RF Plus chip ID");
    mo("scan").listeners.click();
    sendMotion(40,sent.at(-1)[7],[...imu,addr]);
    check(mo("diagnostic").hidden && !mo("fields").hidden,"Rescan restores controls");
    if(addr===0x38 || addr===0x39)check(mo("model").textContent==="ICM-20689 · 0x"+(addr+48).toString(16),"ICM sensor and actual address");
    check(!pc("motion").hidden && mo("bno").hidden===(addr!==0x28),"RF Plus motion sensor display");
    motionReset();joystickReset();
  }
  for(const name of ["Pico 2W Wireless","PicoRecorder nRF"]){
    out.name=name;
    recorderVersionSequence=55;
    const start=sent.length;
    receive({target:{id:"in"},data:Uint8Array.from([...prefix,100,55,80,67,13,16,0,247])});
    check(pc("firmware").textContent==="Firmware v16.0" && motionProbe && sent[start][6]===35,"v16 motion and joystick");
    check(sent.slice(start).some(d=>d[8]===8)===name.startsWith("Pico "),"v16 Wi-Fi only on Pico");
    motionReset();joystickReset();
  }
  for(const [name,addr] of [["PicoRecorder S3 USB",0x68],["PicoRecorder S3",0x39],["PicoRecorder S3",0x28]]){
    out.name=name;
    recorderVersionSequence=57;
    const before=sent.length;
    receive({target:{id:"in"},data:Uint8Array.from([...prefix,100,57,80,67,13,16,0,247])});
    check(motionProbe && sent.length===before+1 && sent[before][6]===35 && pc("joy").hidden,"S3 16.0 probes joystick and skips Wi-Fi");
    if(addr!==0x68){
      receive({target:{id:"in"},data:Uint8Array.from([...prefix,99,sent[before][7],74,0,...jc,247])});
      check(!pc("joy").hidden && !joy("enable").checked,"S3 joystick appears on capability reply");
    }
    pollRecorder();
    check(sent.at(-1)[6]===40,"S3 probes motion");
    sendMotion(40,sent.at(-1)[7],[...imu,addr]);
    check(!pc("motion").hidden && mo("bno").hidden===(addr!==0x28),"S3 motion and compass controls");
    check(pc("joy").hidden===(addr===0x68),"S3 motion independent of joystick");
    motionReset();joystickReset();
  }
  out.name="Pico";
  recorderVersionSequence=60;
  receive({target:{id:"in"},data:Uint8Array.from([...prefix,100,60,80,67,13,15,12,247])});
  check(sent.at(-1)[8]===8 && pc("wireless").hidden,"Probe before exposing Wi-Fi");
  const radioFrame=(id,next,current=2,ap=1)=>receive({target:{id},data:Uint8Array.from([...prefix,101,sent.at(-1)[7],80,67,14,current,next,ap,0,...Array(12).fill(65),247])});
  radioFrame("other",2);
  check(pc("wireless").hidden,"Ignore wireless replies from a different input");
  check(pc("model").textContent!=="Pico 2w wifi","Keep ordinary recorder name");
  receive({target:{id:"in"},data:Uint8Array.from([...prefix,101,sent.at(-1)[7],80,67,15,87,247])});
  check(pc("model").textContent==="Pico 2w wifi" && pc("wireless").hidden,"BLE identity without credentials");
  check(recorderPortLabel(output)==="Pico 2w wifi · BLE MIDI","BLE port label");
  wifiRecorderPorts.clear();
  pc("model").textContent="";
  requestRadio(false);
  radioFrame("in",2);
  check(pc("model").textContent==="Pico 2w wifi","USB Wi-Fi identity");
  check(!pc("wireless").hidden && pc("radio").value==="2","Wi-Fi over USB");
  check(recorderPortLabel(output)==="Pico 2w wifi · USB MIDI","USB port label");
  pc("radio").value="1";
  pc("radio-save").listeners.click();
  check(sent.at(-1)[6]===34 && sent.at(-1)[8]===1,"Save Bluetooth for next boot");
  radioFrame("in",1);
  check(pc("radio-result").textContent.includes("Power cycle"),"Report pending mode");
  check(pc("radio-all").disabled && pc("radio-all").hidden,"Legacy recorder has three modes");
  const newIdentity=()=>{
    recorderVersionSequence=63;
    receive({target:{id:"in"},data:Uint8Array.from([...prefix,100,63,80,67,13,15,15,247])});
  };
  newIdentity();
  radioFrame("in",2);
  check(!pc("radio-all").hidden && !pc("radio-all").disabled,"Combined option enabled");
  pc("radio").value="3";
  pc("radio-save").listeners.click();
  check(sent.at(-1)[6]===34 && sent.at(-1)[8]===3,"Save all connections");
  radioFrame("in",3);
  check(pc("radio-result").textContent.includes("Power cycle"),"Pending combined mode");
  newIdentity();
  radioFrame("in",3,3);
  check(pc("radio-now").textContent==="All connections" && pc("radio").value==="3","Combined startup");
  check(recorderPortLabel(output)==="Pico 2W Wireless · USB MIDI","Combined USB identity");
  newIdentity();
  radioFrame("in",3,3,0);
  check(pc("radio-now").textContent.includes("Wi-Fi failed"),"Report failed AP separately");
  newIdentity();
  receive({target:{id:"in"},data:Uint8Array.from([...prefix,101,sent.at(-1)[7],80,67,15,87,247])});
  check(recorderPortLabel(output)==="Pico 2W Wireless · BLE MIDI","Combined BLE identity");
  for(const [name,count] of [["Pico 2W Wireless",13],["PicoRecorder nRF",11],["PicoRecorder S3",11]]){
    out.name=name;
    recorderVersionSequence=58;
    receive({target:{id:"in"},data:Uint8Array.from([...prefix,100,58,80,67,13,16,3,247])});
    configureSwitches(true);
    check(pc("aux3").options.length===count,"DAC assignments for "+name);
  }
  configureSwitches(false);
  out.name="Pico 2W Wireless";
  recorderVersionSequence=61;
  receive({target:{id:"in"},data:Uint8Array.from([...prefix,100,61,80,67,13,15,10,247])});
  check(pc("profile-save").disabled && !pc("profile-warning").hidden,"Old SH1106 cannot store a profile");
  recorderVersionSequence=62;
  versionFrame("in",62);
  check(!pc("profile-save").disabled && pc("profile-warning").hidden,"SH1106 profile save restored");
  check(pc("image").src.includes("Teensycorder_Original") && !pc("highlight").hidden,"Original fingering image");
  pc("volume").value="75";
  preview.start=async()=>{};
  await speaker.listeners.click();
  const play=(data,id="in")=>receive({target:{id},data});
  play([0x90,64,127]);
  check(pc("playing").textContent==="E4 · 64" && !pc("buttons").hidden,"V9 still displays MIDI notes");
  check(preview.lastUpdate.join(",")==="true,9,64,0,false,0,false,0.75,0,1.62,false,0,true","Bressan with no drone");
  check(pc("bank").options.length===7 && pc("mix").value==="0" && pc("mix-label").textContent==="Drone muted","Seven banks, muted on connect");
  pc("mix").value="32";pc("mix").listeners.input();
  check(preview.lastUpdate[3]===48 && preview.lastUpdate[4] && preview.lastUpdate[5]===32,"Optional C3 drone");
  pc("drone").value="50";pc("drone").listeners.change();
  for(const id of [3,4,5,6,7,8]){
    pc("bank").value=String(id);pc("bank").listeners.change();
    const args=preview.lastUpdate;
    check(args[1]===id && args[2]===64 && args[3]===50 && args[4] && args[6]===(id===8) &&
      args[9]===(id===8?1.62:0.59),"Bank change retains held melody and D3 drone");
  }
  play([0x80,64,0]);
  check(!preview.lastUpdate[4],"Recorder note off stops drone");
  const offTimer=releaseTimer;
  play([0xb0,2,0]);
  check(releaseTimer===offTimer && preview.lastUpdate[2]===64 && preview.lastUpdate[7]===0.75,"Recorder CC2 after Note Off preserves release");
  timers.get(offTimer)();
  check(preview.lastUpdate[2]===null && !timers.has(offTimer),"Recorder release expires");
  play([0x90,64,127]);play([0x80,64,0]);play([0xb0,120,0]);
  check(!releaseTimer && preview.lastUpdate[2]===null,"Recorder panic releases immediately");
  play([0x90,64,127]);
  pc("mix").value="0";pc("mix").listeners.input();
  check(!preview.lastUpdate[4] && preview.lastUpdate[2]===64,"Mute drone while holding note");
  sampleRateChoice.value="android";
  playRecorder();
  check(selectedRate()===48000 && preview.lastUpdate[10]===true,"Android recorder preset");
  sampleRateChoice.value="0";
  playRecorder();
  check(selectedRate()===0 && preview.lastUpdate[10]===false,"Auto restores regular playback");
  play([0xe0,0,96]);
  check(preview.lastUpdate[8]===1,"Recorder MIDI bend reaches the browser");
  play([0xe0,0,64]);
  check(preview.lastUpdate[8]===0,"Recorder MIDI bend returns to centre");
  updatePressure(4095,218,1050);
  play([0x90,64,127]);
  check(preview.lastUpdate[2]===null && !pc("pressure-warning").hidden,"Saturated pressure silences notes");
  updatePressure(149,218,1050);
  check(pc("pressure-warning").hidden,"Resting pressure clears warning");
  play([0x91,67,100]);
  play([0x81,64,0]);
  play([0x90,70,120],"wrong");
  play([0xb1,2,40]);
  check(pc("staff").innerHTML.includes(miniStaff(67)) && pc("playing").textContent==="G4 · 67","Playing shows a single staff and MIDI number");
  check(preview.lastUpdate[9]===1.62,"PicoRecorder uses the higher melody level");
  check(preview.lastUpdate[2]===67 && preview.lastUpdate[7]===30/127,"Legato, input isolation and breath");
  play([0xb1,2,0]);
  check(preview.lastUpdate[2]===null,"Zero breath stops playback");
  await speaker.listeners.click();
  check(!preview.lastUpdate[0],"Mute recorder");
  check(pc("live").textContent.includes("D5") && pc("caption").textContent.includes("40"),"Original chart");
  pollRecorder();
  replyPC("wrong",0);
  check(recorderProfile===1,"Ignore unrelated MIDI input");
  replyPC();
  const buttons=(offset,id="in",flags=0)=>receive({target:{id},data:Uint8Array.from(
    [...prefix,98,monitorSequence,80,67,10,1,2,(8192+offset)&127,(8192+offset)>>7,2,0,flags,247])});
  buttons(12,"other");
  check(recorderShift===undefined,"Ignore other ports");
  for (const [profile,svg] of recorderImages.entries()) {
    check(shiftedRecorderSVG(svg,profile,0)===svg,"Original chart labels match the fingering table");
    const shifted=shiftedRecorderSVG(svg,profile,12);
    check(svg.includes(chartStaff(59)) && shifted.includes(chartStaff(71)) && !shifted.includes(chartStaff(59)), "Staff follows recorder transpose");
    check(shifted.includes(">C5</text>") && !shifted.includes(">C4</text>"),"Full-size chart shifts by an octave");
  }
  for (const profile of [0,1,2]) {
    renderRecorderChart(profile,3,0);
    check(pc("live").textContent.includes("C♯5") && !pc("highlight").hidden,"Both thumb pads alone give C sharp 5");
    renderRecorderChart(profile,0x803,0);
    check(pc("highlight").hidden,"Thumb-only alternate requires bell open");
  }
  for (let i=0;i<12;i++) {
    renderRecorderChart(2,1<<i,0);
    check((pc("pads").innerHTML.match(/class="touched"/g)||[]).length===1,"Physical pads remain separate");
  }
  renderRecorderChart(1,0x800,0);
  check(pc("pads").attributes["aria-label"]==="Touched: Bell" && pc("highlight").hidden,"Unmatched contact still shown");
  for(const profile of [0,1,2]) for(let mask=0;mask<4096;mask++) {
    const key=recorderKey(profile,mask);
    const count=recorderCharts[profile].filter(([closed,,either=0])=>(key & ~either)===closed).length;
    check(count<=1,"Duplicate recorder fingering");
  }
  for (const profile of [0,1]) for (const hole6 of [0,128,256,384])
    check(recorderMatch(profile,111|hole6)?.[1]===68,"G sharp 4 accepts all hole 6 states");
  for(const [profile,total] of [[0,212],[1,151]]) {
    let playable=0;
    for(let raw=0;raw<4096;raw++) if(recorderMatch(profile,raw)) playable++;
    check(playable===total,"Double and legacy pad combinations");
    for(const pads of [0,512,1024,1536]){
      check(!recorderMatch(profile,0x803|pads),"C sharp thumb fingering requires open bell");
      check(recorderMatch(profile,7|pads)[1]===71,"Rest little finger on B4");
    }
  }
  check(recorderMatch(0,0x7bf)[1]===65 && recorderMatch(0,0x1bf)[1]===66 &&
    recorderMatch(0,0x7b5)[1]===85 && recorderMatch(0,0x1b5)[1]===86,"Double Hole pitch exceptions");
  check(recorderMatch(1,0x7fc)[1]===74 && recorderMatch(1,0x1fc)[1]===75,"Original D5 and D sharp");
  const single=recorderCharts[2];
  check(single.filter(row=>(row[2]&1536)===1536).length===31,"31 optional hole 7 fingerings");
  for(const pads of [512,1024,1536]){
    for(const [open,high,low] of [[0x9ff,61,59],[0x1ff,62,60],[0x1fc,75,74]]){
      check(recorderMatch(2,open)[1]===high && recorderMatch(2,open|pads)[1]===low,"Hole 7 separates existing notes");
    }
    check(recorderMatch(2,8|pads)[1]===74 && recorderMatch(2,7|pads)[1]===71,"D5 and B4 with little finger resting");
  }
  check(single.length===38 && new Set(single.map(row=>row[1])).size===33,"Single Hole Recorder note range");
  let matches=0;
  for(let raw=0;raw<4096;raw++) {
    const key=(raw&0x87f) | (raw&384?384:0) | (raw&1536?1536:0);
    const hits=single.filter(([closed,,optional])=>(key & ~optional)===closed);
    check(hits.length<=1 && recorderMatch(2,raw)===hits[0],"Ambiguous or incorrect single-hole mask "+raw);
    matches+=hits.length;
  }
  check(matches===292 && recorderMatch(2,45)[1]===80 && recorderMatch(2,109)[1]===83,"Hole 5 separates G sharp and B");
  for(const six of [128,256,384]) for(const seven of [512,1024,1536]) {
    renderRecorderChart(2,127|six|seven,0);
    check(pc("live").textContent.includes("C4") && !pc("highlight").hidden,"Either pad on 6 and 7");
  }
  renderRecorderChart(2,93|256|512,0);
  check(pc("live").textContent.includes("F♯5") && !pc("highlight").hidden,"Wildcard chart highlight");
  renderRecorderChart(1,8,150);
  const marker=pc("highlight").style.left;
  buttons(12);
  check(pc("live").textContent.includes("D6") && !pc("highlight").hidden &&
    pc("highlight").style.left===marker,"Held fingering transposes without moving the marker");
  check(!pc("buttons").hidden && pc("base").textContent==="C5" && pc("pitch").textContent==="D6 · Re6","Octave up without breath");
  buttons(-1);
  check(pc("base").textContent==="B3" && pc("pitch").textContent==="C♯5 · Do♯5","Semitone down");
  pc("profile").value="0";
  writeRecorder(32);
  check(sent.at(-1).length===22 && sent.at(-1)[11]===0,"Apply profile");
  replyPC("in",0);
  check(pc("live").textContent.includes("C5") && pc("caption").textContent.includes("31"),"V8 chart");
  buttons(0);
  check(pc("image").src.includes("Picocorder_V8") && pc("live").textContent.includes("C♯5") &&
    pc("base").textContent==="C4","SW9 restores unshifted V8 labels and C4");
  writeRecorder(33);
  check(sent.at(-1)[6]===33,"Save only on explicit request");
  replyPC("in",0);
  pc("profile").value="2";
  writeRecorder(33);
  check(sent.at(-1)[11]===2,"Single Hole Recorder save");
  replyPC("in",2);
  check(recorderProfile===2 && pc("image").src.includes("Teensycorder_single") && pc("caption").textContent.includes("38"),"Single-hole reply and chart");
  pc("profile").value="0";
  writeRecorder(32);
  replyPC("in",0);
  check(pc("mode-field").hidden,"Legacy mode unavailable");
  buttons(0,"in",4);
  check(!pc("mode-field").hidden && pc("mode").value==="0","Breath default");
  play([0x90,60,16]);
  check(preview.lastUpdate[7]>0.3,"Gentle breath lifts the attack");
  let previousLevel=0;
  for (let cc=1;cc<=127;cc++) {
    play([0xb0,2,cc]);
    const level=preview.lastUpdate[7];
    check(level>previousLevel && level<=0.75,"Breath rises smoothly within slider range");
    previousLevel=level;
  }
  check(previousLevel===0.75,"Full breath retains its original level");
  play([0xb0,2,0]);
  check(preview.lastUpdate[7]===0 && liveNote===null,"Breath release is silent");
  pc("mode").value="1";
  buttons(0,"in",4);
  writeRecorder(33);
  const frame=sent.at(-1);
  check(frame.length===23 && frame[10]===11 && frame[21]===1 && frame[6]===33,"Save Touch after poll");
  replyPC("in",0);
  updatePressure(0,218,1050);
  play([0x90,60,100]);
  check(preview.lastUpdate[7]===0.75*(100/127),"Touch retains its original level");
  check(liveNote===60 && !recorderPressureFault,"Touch ignores disconnected pressure sensor");
  play([0x80,60,0]);
  pc("mode").value="0";
  writeRecorder(32);
  check(sent.at(-1)[21]===0 && sent.at(-1)[6]===32,"Apply Breath");
  replyPC("in",0);
  updatePressure(4095,218,1050);
  check(recorderPressureFault,"Breath protection restored");
  const assignments=(id="in")=>receive({target:{id},data:Uint8Array.from(
    [...prefix,99,monitorSequence,80,67,12,9,10,16,17,18,19,247])});
  assignments("wrong");
  check(pc("switch3").hidden,"Ignore assignments from another port");
  assignments();
  check(!pc("switch3").hidden && pc("aux3").value==="9" && pc("cc3").value==="18" &&
    pc("aux4").value==="10","Map SW5 and SW6");
  {
    const oldName=out.name;
    out.name="Pico 2W Wireless";
    recorderVersionSequence=58;
    receive({target:{id:"in"},data:Uint8Array.from([...prefix,100,58,80,67,13,16,3,247])});
    check(!pc("oct-reset").hidden && !pc("semi-reset").hidden && !pc("dac-help").hidden,"Pico paired controls");
    const before=sent.length;
    pc("dac-defaults").listeners.click();
    check(sent.length===before && pc("aux3").value==="11" && pc("aux4").value==="12","Preview DAC defaults");
    pc("profile").value="2";pc("mode").value="1";
    pc("buttons-apply").listeners.click();
    const frame=sent.at(-1);
    check(frame[6]===32 && frame[11]===0 && frame[21]===0 && frame[22]===11 && frame[23]===12,"Buttons only");
    replyPC("in",0);
    check(pc("profile").value==="2" && pc("mode").value==="1","Retain drafts");
    pc("aux3").value="9";pc("aux4").value="10";
    pc("buttons-save").listeners.click();
    check(sent.at(-1)[6]===33 && sent.at(-1)[22]===9,"Save buttons");
    replyPC("in",0);
    out.name=oldName;
  }
  buttons(0,"in",4 | (2<<4));
  pc("profile").value="2";
  pc("mode").value="1";
  pc("cc3").value="120";
  writeRecorderMode(32);
  const modeFrame=sent.at(-1);
  check(modeFrame[6]===32 && modeFrame[11]===0 && modeFrame[17]===65 && modeFrame[21]===1 &&
    modeFrame.slice(22).join(",")==="9,10,16,17,18,19,247","Mode Apply preserves applied profile, latency and switches");
  replyPC("in",0);
  check(pc("profile").value==="2" && pc("cc3").value==="120","Keep unrelated edits");
  pc("mode").value="0";
  writeRecorderMode(33);
  check(sent.at(-1)[6]===33 && sent.at(-1)[21]===0,"Set Breath as default");
  replyPC("in",0);
  pc("profile").value="0";
  const beforeInvalid=sent.length;
  writeRecorder(33);
  check(sent.length===beforeInvalid,"Reject channel mode CC");
  pc("cc3").value="0";
  pc("aux1").value="10";
  pc("aux2").value="9";
  assignments();
  writeRecorder(33);
  const packet=sent.at(-1);
  check(packet.length===29 && packet[10]===12 && packet.slice(19).join(",")==="10,9,0,9,10,16,17,0,19,247","Preserve edits and save all four switches");
  replyPC("in",0);
  pc("profile").value="2";
  pc("mode").value="1";
  pc("touch").value="20";
  pc("profile").listeners.change();
  check(!pc("profile-apply").disabled && !pc("profile-save").disabled,"Profile buttons available");
  pc("profile-apply").listeners.click();
  check(sent.at(-1)[6]===32 && sent.at(-1)[11]===2 && sent.at(-1)[12]===5 && sent.at(-1)[21]===0,"Profile only, no draft edits");
  replyPC("in",2);
  check(pc("touch").value==="20" && pc("mode").value==="1","Keep pending edits");
  pc("profile-save").listeners.click();
  check(sent.at(-1)[6]===33 && sent.at(-1)[11]===2,"Save profile as default");
  replyPC("in",2);
  check(!pc("pending").hidden && pc("pending-text").textContent.includes("play mode") &&
    pc("pending-text").textContent.includes("touch threshold"),"Partial save keeps pending changes");
  pc("apply-all").listeners.click();
  const all=sent.at(-1);
  check(all[6]===32 && all[11]===2 && all[12]===20 && all[21]===1 && all.length===29 &&
    pc("apply-all").disabled,"Apply everything in one temporary write");
  const answerAll=result=>receive({target:{id:"in"},data:Uint8Array.from([...prefix,96,sent.at(-1)[7],80,67,9,result,
    2,result?5:20,82,1,26,8,1,30,2,4,8,0,22,1,247])});
  answerAll(2);
  check(!pc("pending").hidden && !pc("apply-all").disabled &&
    pc("pending-text").textContent.includes("Stop playing"),"Rejected write can be retried");
  pc("apply-all").listeners.click();
  answerAll(0);
  check(pc("pending").hidden,"Confirmed changes clear pending bar");
  // Simulate Chrome suspending the app with a read outstanding.
  pollRecorder();
  recorderLast=lastTick=Date.now()-30000;
  pollRecorder();
  check(!retryRecorder && recorderActive && sent.at(-1)[8]===6,"Resume with a fresh polling window");
  replyPC();
  speakerOn=true;
  pc("touch").value="12";
  pollRecorder();
  recorderLast=Date.now()-4000;
  pollRecorder();
  check(retryRecorder && recorderActive && speakerOn && sent.at(-1)[8]===5 &&
    !pc("panel").hidden,"Missing reply uses short read and keeps speaker");
  const stalledCount=sent.length;
  pollRecorder();
  check(sent.length===stalledCount,"Retry is throttled");
  replyPC("wrong");
  check(retryRecorder,"Unrelated MIDI cannot end recovery");
  replyPC();
  check(!retryRecorder && speakerOn && pc("touch").value==="12" && !pc("link").textContent,
    "Recovery preserves pending edits and audio");
  const writeStart=sent.length;
  writeRecorder(33);
  recorderWrite.started=Date.now()-4000;
  pollRecorder();
  check(!recorderWrite && !pc("save").disabled && pc("result").textContent.includes("No confirmation"),
    "Unconfirmed save unlocks controls");
  writeRecorder(33);
  check(sent.slice(writeStart).filter(m=>m[6]===33).length===1,"No automatic save replay");
  let closes=0,opens=0;
  for(const p of [input,out]){
    p.close=async()=>{closes++;refreshPorts();};
    p.open=async()=>{opens++;refreshPorts();};
  }
  nextProbe=nextReopen=lastPerformance=0;pollRecorder();
  check(!closes,"Do not reopen Bluetooth MIDI ports");
  wifiRecorderPorts.clear();out.name="Pico 2W USB";
  lastPerformance=Date.now();nextProbe=nextReopen=0;
  pollRecorder();
  check(!closes,"Live MIDI protects active ports");
  lastPerformance=nextProbe=nextReopen=0;
  pollRecorder();
  for(let i=0;i<8;i++)await Promise.resolve();
  check(closes===2 && opens===2 && input.onmidimessage===receive && recorderActive,"Reopen selected pair only");
  pollRecorder();replyPC();
  check(!retryRecorder && speakerOn,"Reconnect after soft reopen");
  const normalSend=out.send;
  out.send=()=>{throw new Error("transport busy")};
  pollRecorder();
  check(recorderActive && retryRecorder,"Transient output failure retains recorder selection");
  out.send=normalSend;
  out.state="disconnected";
  refreshPorts();
  const count=sent.length;
  pollRecorder();
  writeRecorder(33);
  check(pc("panel").hidden && !byId("chanter-layout").hidden && sent.length===count,"Disconnect clears recorder controls");
  const win={id:"wi",state:"connected",name:"WARBL"};
  const wout={id:"wo",state:"connected",name:"WARBL",send:d=>sent.push(d)};
  midi={inputs:new Map([[win.id,win]]),outputs:new Map([[wout.id,wout]])};
  byId("warbl-volume").value="75";
  refreshPorts();
  check(warblActive && !byId("warbl-panel").hidden && !output && sent.length===count,"WARBL listens without sending setup commands");
  await speaker.listeners.click();
  const sendWarbl=data=>win.onmidimessage({target:win,data});
  sendWarbl([0x92,74,100]);
  check(preview.lastUpdate[0] && preview.lastUpdate[2]===74 && preview.lastUpdate[6],"WARBL Traverso");
  sendWarbl([0xb2,2,64]);
  check(preview.lastUpdate[7]===0.75*64/127,"WARBL breath");
  wb("shift").value="1";
  wb("drone").value="48";
  wb("cc").value="64";
  sendWarbl([0xe2,0,96]);
  check(preview.lastUpdate[8]===1 && preview.lastUpdate[3]===48 && preview.lastUpdate[4],"WARBL drone and bend");
  check(wb("sounding").innerHTML.includes(miniStaff(75)) && wb("sounding").innerHTML.includes("D♯5 · Re♯5") && wb("sounding").innerHTML.includes("Drone C3"),"WARBL fixed do and drone");
  check(wb("staff").innerHTML===miniStaff(75) && wb("drone-display").textContent==="Drone C3 · Do3","WARBL notation");
  sendWarbl([0xb2,64,127]);
  check(!preview.lastUpdate[4],"WARBL CC drone toggle");
  wb("shift").value="0";
  sendWarbl([0x92,76,99]);
  sendWarbl([0x82,74,0]);
  check(preview.lastUpdate[2]===76,"WARBL legato");
  sendWarbl([0x92,76,0]);
  check(preview.lastUpdate[2]===76 && releaseTimer,"WARBL zero-velocity note holds");
  timers.get(releaseTimer)();
  check(preview.lastUpdate[2]===null,"WARBL note off");
  sendWarbl([0x92,69,100]);
  sendWarbl([0x82,69,0]);
  const unplugTimer=releaseTimer;
  midi.inputs.clear();
  refreshPorts();
  check(!timers.has(unplugTimer) && !warblActive && byId("warbl-panel").hidden && !preview.lastUpdate[0] && sent.length===count,"WARBL unplug stops playback");
})();
`;

let finished = false, failure;
const completion = Promise.all([
  new Function("pageSource",setup + source + "\n" + tests + "\n" + tonicTests)(pageSource),
  new Function("recorderImages","fetch",setup + source + "\n" + recorderTests)(recorderImages, async path=>({ok:true,text:async()=>recorderImages[path.includes("single")?2:path.includes("Original")?1:0]})),
]).then(
  () => { finished = true; },
  error => { failure = error; finished = true; },
);
if (typeof drainMicrotasks === "function") {
  drainMicrotasks();
  if (!finished) throw new Error("Tonic tests did not finish");
  if (failure) throw failure;
  print("MIDI discovery, fingering chart and tonic tests passed");
} else {
  completion.then(() => {
    if (failure) {
      console.error(failure);
      process.exitCode = 1;
    } else console.log("MIDI discovery, fingering chart and tonic tests passed");
  });
}
