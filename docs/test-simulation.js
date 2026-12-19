// Run with JavaScriptCore: jsc docs/test-simulation.js -- <firmware oracle JSON>.
const core = readFile("docs/simulation-core.js");
const data = JSON.parse(readFile("docs/simulation-data.json"));
const preview = JSON.parse(readFile("docs/preview-samples.json"));
const oracle = JSON.parse(readFile(arguments[0]));
const test = `
function assert(ok, message) { if (!ok) throw new Error(message); }
assert(data.fingerings.length === oracle.length, "all firmware fingerings are present");
for (let i = 0; i < oracle.length; i++) {
  for (let mask = 0; mask < 2048; mask++) {
    const note = simulationNote(data.fingerings[i], mask);
    assert((note === null ? 255 : note) === oracle[i][mask],
      "firmware fingering mismatch: " + i + " mask " + mask);
  }
}
const banks = simulationBanks(preview, data.traverso);
assert(banks.length === 6 && banks[5].name === "Traverso", "all six sample banks are available");
assert(banks[5].notes.length === 6 && banks[5].notes[0].rootHz > 200,
  "Traverso keeps its measured root frequencies");
assert(banks[0].notes[0].rootHz === 44100 / banks[0].notes[0].pcm.length,
  "original single-cycle samples use their actual root frequencies");

const sources = [];
class FakeParam {
  constructor() { this.value = 0; }
  cancelScheduledValues() {}
  setTargetAtTime(value) { this.value = value; }
  setValueAtTime(value) { this.value = value; }
  linearRampToValueAtTime(value) { this.value = value; }
}
class FakeContext {
  constructor() { this.state = "running"; this.currentTime = 0; this.destination = {}; }
  resume() { return Promise.resolve(); }
  createBuffer() { return {copyToChannel() {}}; }
  createBufferSource() {
    const source = {playbackRate: new FakeParam(), connect() { return this; },
      start() { this.started = true; }, stop() { this.stopped = true; }};
    sources.push(source);
    return source;
  }
  createGain() { return {gain: new FakeParam(), connect() { return this; }}; }
}
const window = {AudioContext: FakeContext};
return (async () => {
  const audio = new SimulationAudio(44100);
  await audio.start();
  audio.update(true, banks[5], 5, 58, 36, true, 50, 35);
  assert(sources.length === 2 && sources.every(s => s.started), "chanter and drone start");
  const expectedRate = 440 * 2 ** ((58 - 69) / 12) / banks[5].notes[0].rootHz;
  assert(Math.abs(sources[0].playbackRate.value - expectedRate) < 1e-8,
    "multi-cycle Traverso plays at the requested pitch");
  assert(audio.noteVoice.gain.gain.value === 0.135, "master volume is applied");
  audio.update(true, banks[5], 5, 60, 36, true, 50, 0);
  assert(sources[0].stopped && sources.length === 3 && audio.droneVoice.gain.gain.value === 0,
    "changing notes stops the old chanter and drone volume can be muted");
  audio.update(false, banks[5], 5, null, 36, false, 50, 35);
  assert(sources[1].stopped && sources[2].stopped, "muting stops both voices");
})();`;
let finished = false, failure;
new Function("data", "preview", "oracle", core + "\n" + test)(data, preview, oracle).then(
  () => { finished = true; }, error => { failure = error; finished = true; }
);
drainMicrotasks();
if (!finished) throw new Error("Audio test did not finish");
if (failure) throw failure;
print("Simulator fingering and audio tests passed");
