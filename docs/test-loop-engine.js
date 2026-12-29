// Run from the repository root with node docs/test-loop-engine.js.
const assert=require("node:assert/strict");
const fs=require("node:fs"),vm=require("node:vm");
const read=file=>fs.readFileSync("docs/"+file,"utf8");
async function check(sampleRate) {
  let Processor;
  class AudioWorkletProcessor {
    constructor(){this.port={postMessage(){}};}
  }
  const env={sampleRate,AudioWorkletProcessor,registerProcessor(name,type){Processor=type;},
    URL,document:{baseURI:"https://example.org/"},fetch:async url=>({
      ok:true,json:()=>JSON.parse(read(url.pathname.slice(1)))})};
  vm.runInNewContext(read("loop-engine.js"),env);
  const Preview=vm.runInNewContext(read("live-audio.js")+"\nChanterPreview",env);
  const audio=new Preview();
  await audio.loadSamples();
  assert.equal(audio.bressan,undefined);
  const chanterLoops=audio.prepareLoops().loops.length;
  await audio.loadSamples(true);
  assert.equal(audio.prepareLoops().loops.length,chanterLoops+32);
  audio.context={sampleRate};
  const engine=new Processor({processorOptions:audio.prepareLoops()});
  audio.processor={port:{postMessage:data=>engine.port.onmessage({data})}};
  function render(n){
    const block=new Float32Array(128),result=[];
    for(let i=0;i<n;i++){
      engine.process([],[[block]]);
      result.push(...block);
    }
    assert(result.every(Number.isFinite));
    return result;
  }
  assert.equal(audio.bressan.notes.length,32);
  for(let note=65;note<=96;note++){
    audio.update(true,9,note,0,false,0,false,1,0,1.62,false,0,true);
    render(20);
    const samples=render(36);
    assert(Math.max(...samples)>.05 && Math.max(...samples.map(Math.abs))<.65);
    const period=Math.round(sampleRate/(440*2**((note-69)/12)));
    const diff=samples.slice(period).reduce((s,x,i)=>s+(x-samples[i])**2,0);
    assert(diff/samples.reduce((s,x)=>s+x*x,0)<.35,"Bressan pitch "+note);
  }
  for(const smooth of [false,true]){
    const play=(n,e)=>audio.update(true,9,n,0,false,0,false,e,0,1.62,smooth,0,true);
    play(69,1);
    render(1);
    const held=engine.voices.find(v=>v.key==="rec:9:69");
    const start=held.envelope;
    play(69,.4);
    render(1);
    assert(held.envelope>start && held.expression<held.target/.4);
    play(71,1);
    render(1);
    assert(held.envelope>0 && held.envelope<2*start);
    render(Math.ceil(.012*sampleRate/128));
    assert(held.gain<1e-6);
  }
  for(const note of [60,69,71,74]){
    audio.update(true,8,note,0,false,0,true,1,0,1.62);
    render(16);
    const data=render(160);
    assert(Math.max(...data)>.1 && Math.max(...data)<.7);
    const hz=440*2**((note-69)/12);
    const period=Math.round(sampleRate/hz);
    const error=data.slice(period).reduce((s,x,i)=>s+(x-data[i])**2,0);
    const power=data.slice(period).reduce((s,x)=>s+x*x,0);
    assert(error/power<.22,"Incorrect pitch at "+note+" on "+sampleRate);
  }
  for(const note of [69,71,71,74,69]){
    audio.update(true,8,note,0,false,0,true,1,0,1.62,true);
    const block=render(12);
    assert(Math.max(...block)>.01 && Math.max(...block.map(Math.abs))<.7);
  }
  for(let bank=3;bank<=8;bank++){
    audio.update(true,bank,72,48,true,35,bank===8);
    render(25);
    assert(engine.voices[4].gain>0 || engine.voices.slice(5).some(v=>v.gain>0));
    const v=engine.voices.find(v=>v.key!==null);
    const phase=v.offset;
    audio.update(true,bank,72,48,true,35,bank===8,.3,.5);
    assert.equal(v.offset,phase);
    render(4);
  }
  for(let i=0;i<120;i++){
    audio.update(true,8,60+i%16,0,false,0,true,.8,0,1.62);
    const data=render(1);
    assert(data.every(x=>Math.abs(x)<1));
  }
  audio.update(false);
  render(Math.ceil(.035*sampleRate/128)); // allow 35 ms for the release tail
  assert(render(1).every(x=>x===0));
  console.log("Loop engine passed at",sampleRate,"Hz");
}
(async()=>{for (const hz of [44100,48000,96000]) await check(hz);})()
  .catch(e=>{console.error(e);process.exitCode=1;});
