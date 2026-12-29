// Run with JavaScriptCore: jsc docs/test-live-audio.js
const source = readFile("docs/live-audio.js");
const bressanData=JSON.parse(readFile("docs/bressan-a440.json"));
const previewData = JSON.parse(readFile("docs/preview-samples.json"));
const simulationData = JSON.parse(readFile("docs/simulation-data.json"));
const tests = `
function assert(ok, message) { if (!ok) throw new Error(message); }
const document = {baseURI: "https://example.test/"};
const tr = text => text;
class URL {
  constructor(path) { this.pathname = path.split("?")[0]; }
}
let fail = true;
function fetch(url) {
  if (fail && url.pathname.endsWith("simulation-data.json")) return Promise.resolve({ok: false});
  return Promise.resolve({ok: true, json: () => Promise.resolve(
    url.pathname.endsWith("preview-samples.json") ? previewData : url.pathname.endsWith("bressan-a440.json") ? bressanData : simulationData)});
}
const sources = [];
function setTimeout(fn){fn();}
class Param {
  cancelAndHoldAtTime() {}
  cancelScheduledValues() {}
  setValueAtTime(value) { this.value = value; }
  setTargetAtTime(value) { this.value = value; }
  linearRampToValueAtTime(value) { this.value = value; }
}
class AudioContext {
  constructor(options={}) {
    if(options.sampleRate===12345) throw Error("Unsupported rate");
    this.currentTime=0;
    this.destination={};
    this.sampleRate=options.sampleRate || 48000;
  }
  close(){this.closed=true;return Promise.resolve();}
  resume() { return Promise.resolve(); }
  createBuffer(channels, length, rate) {
    return {duration: length / rate, copyToChannel(pcm) { this.pcm = pcm; }};
  }
  createBufferSource() {
    const source = {playbackRate: new Param(), connect() { return this; },
      start() {}, stop() { this.stopped = true; }};
    sources.push(source);
    return source;
  }
  createGain() { return {gain: new Param(), connect() { return this; }}; }
}
return (async () => {
  const audio = new ChanterPreview();
  let failed = false;
  try { await audio.start(); } catch (error) { failed = error.message === "Could not load the sample banks."; }
  assert(failed, "sample loading errors are reported");
  fail = false;
  await audio.start();
  const sample = simulationData.traverso.notes[0];
  const drone = simulationData.traverso.drone;
  audio.update(true, 8, sample.note, 43, true, 35, true);
  const hz = note => 440 * 2 ** ((note - 69) / 12);
  assert(sources.length === 2 && sources[0].buffer.pcm.length === sample.pcm.length,
    "Traverso uses recorded PCM for the chanter");
  assert(Math.abs(sources[0].playbackRate.value - hz(sample.note) * sources[0].buffer.duration / 16) < 1e-8 &&
    Math.abs(sources[1].playbackRate.value - hz(43) / drone.rootHz) < 1e-8,
    "multi-cycle chanter and drone loops use their recorded root frequencies");
  audio.update(true, 8, sample.note, 45, true, 35, true);
  assert(Math.abs(sources[1].playbackRate.value - hz(45) / drone.rootHz) < 1e-8,
    "retuning retains the drone's root frequency");

  audio.update(true, 8, sample.note, 45, true, 35, false);
  assert(sources[0].stopped && sources[1].stopped && sources.length === 4,
    "switching to legacy audio replaces both voices");
  assert(Math.abs(sources[2].playbackRate.value - hz(sample.note) * sources[2].buffer.duration) < 1e-8,
    "legacy single-cycle audio keeps its original pitch");
  audio.update(false, 8, null, 45, false, 35, false);
  assert(sources[2].stopped && sources[3].stopped, "muting stops both voices");
  const e4 = simulationData.traverso.notes.find(note => note.note === 64);
  audio.update(true, 8, 64, 45, true, 35, true);
  assert(Math.abs(sources[4].playbackRate.value - hz(64) / e4.rootHz) < 1e-8 &&
    Math.abs(sources[4].playbackRate.value - 0.488) < 0.01,
    "the octave-high E4 recording is played at E4 in the browser preview");
  audio.update(true,8,64,0,false,0,true,0.5);
  assert(sources.length===6 && sources[5].stopped && audio.chanter.gain.gain.value===0.135,
    "Recorder breath changes Traverso gain without restarting or droning");
  for (const level of [0, 0.5, 100/127, 1]) {
    audio.update(true,8,64,0,false,0,true,level,0,1.62);
    assert(sources.length===6 && audio.chanter.gain.gain.value===1.62*level,
      "Recorder volume and breath scale without restarting the note");
  }
  for (const {pcm} of simulationData.traverso.notes)
    assert(pcm.every(value=>Math.abs(value)*1.62/32768<0.6),"Recorder peak headroom");
  audio.update(true,8,64,0,false,0,true,0.5,1);
  assert(audio.chanter.level===0.135,"Default playback level restored for WARBL");
  assert(sources.length===6 && Math.abs(sources[4].playbackRate.value-hz(65)/e4.rootHz)<1e-8,
    "WARBL bends a sustained note without restarting the sample");
  audio.update(true,8,64,0,false,0,true,0.5,0);
  assert(Math.abs(sources[4].playbackRate.value-hz(64)/e4.rootHz)<1e-8,"Bend returns to centre");
  // Measure the strongest loop frequency independently of the tuning tags.
  for (const note of [58,59,60,61,63,64,65]) {
    audio.update(true,8,note,0,false,0,true);
    const source = audio.chanter.source;
    const {pcm,duration} = source.buffer;
    let peak = 0, cycles = 0;
    for (let k=1; k<=64; k++) {
      let x=0, y=0;
      for (let i=0; i<pcm.length; i++) {
        const phase = 2*Math.PI*k*i/pcm.length;
        x += pcm[i]*Math.cos(phase);
        y += pcm[i]*Math.sin(phase);
      }
      const power = x*x+y*y;
      if (power>peak) { peak=power; cycles=k; }
    }
    const pitch = cycles / duration * source.playbackRate.value;
    assert(Math.abs(pitch-hz(note)) < 0.1, "Traverso pitch for MIDI "+note+" was "+pitch);
  }
  for(const rate of [44100,96000,48000,0]){
    const previous=audio.context;
    await audio.start(rate);
    assert(previous.closed && audio.context.sampleRate===(rate||48000),"Rate change replaces context");
    audio.update(true,8,69,0,false,0,true);
    assert(audio.chanter && !audio.chanter.source.stopped,"Held note restored");
  }
  await audio.start(48000);
  const play = key => audio.update(true,8,key,0,false,0,true,1,0,1.62,true);
  play(71);
  const first=audio.chanter;
  assert(Math.abs(first.level-1.62*10**(-6/20))<1e-6,"Android headroom");
  play(71);
  assert(first===audio.chanter,"No duplicate attack");
  play(69);
  assert(first.source.stopped && first.gain.gain.value===0,"Outgoing voice released");
  play(71);
  assert(first.source.buffer===audio.chanter.source.buffer,"Reuse B4 PCM");
  await audio.loadSamples(true);
  const recorder=(n,e)=>audio.update(true,9,n,0,false,0,false,e,0,1.62,false,0,true);
  recorder(69,1);
  const held=audio.chanter;
  audio.context.currentTime+=.003;
  recorder(69,.3);
  assert(held===audio.chanter && held.envelope.gain.value===1,"Expression preserves recorder attack");
  recorder(71,1);
  assert(held.source.stopped && held.envelope.gain.value===0,"Short recorder release");
  const kept=audio.context;
  try { await audio.start(12345); } catch {}
  assert(audio.context===kept && !kept.closed,"Unsupported rate preserves playback");
})();`;
let finished = false, failure;
new Function("bressanData","previewData", "simulationData", source + "\n" + tests)(bressanData,previewData, simulationData).then(
  () => { finished = true; }, error => { failure = error; finished = true; }
);
drainMicrotasks();
if (!finished) throw new Error("Audio test did not finish");
if (failure) throw failure;
print("Configurator browser audio tests passed");
