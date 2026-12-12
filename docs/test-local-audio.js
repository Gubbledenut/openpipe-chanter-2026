// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
// Run with JavaScriptCore's jsc or Node.js from the repository root.
const source = typeof readFile === "function"
  ? readFile("docs/live-audio.js")
  : require("fs").readFileSync("docs/live-audio.js", "utf8");

const tests = `
function assert(value, message) { if (!value) throw new Error(message); }
const tr = text => text;
const preview = new ChanterPreview();
const rate = 44100;
const samples = Float32Array.from({length: rate * 2}, (_, i) =>
  0.3 * Math.sin(2 * Math.PI * 1058 * i / rate));
const buffer = {sampleRate: rate, duration: 2, getChannelData() { return samples; }};
const pitch = preview.estimatePitch(buffer);
assert(Math.abs(pitch - 1058) < 10, "detect high Traverso sample pitches without an octave error");
let rejected = false;
try {
  preview.estimatePitch({sampleRate: rate, getChannelData() { return new Float32Array(rate * 2); }});
} catch { rejected = true; }
assert(rejected, "reject a silent sample");
let stops = 0;
preview.context = {
  currentTime: 0,
  destination: {},
  createBufferSource() {
    return {
      playbackRate: {setValueAtTime(value) { this.value = value; }},
      connect() { return {connect() {}}; },
      start() {},
      stop() { stops++; },
    };
  },
  createGain() { return {gain: {setValueAtTime() {}, linearRampToValueAtTime() {}, setTargetAtTime() {}}}; },
};
preview.setTraverso([{buffer, frequency: pitch}]);
preview.update(true, "traverso", 69, 45, true);
assert(preview.chanter && !preview.drone, "play a local note without a drone");
assert(Math.abs(preview.chanter.source.playbackRate.value - 440 / pitch) < 0.001, "transpose from the recorded pitch");
preview.update(true, "traverso", null, 45, false);
assert(!preview.chanter && stops === 1, "stop the local note on note-off");
`;

new Function(source + "\n" + tests)();
if (typeof print === "function") print("Local sample playback tests passed");
else console.log("Local sample playback tests passed");
