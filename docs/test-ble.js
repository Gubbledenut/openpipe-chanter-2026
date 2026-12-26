// Run with node docs/test-ble.js
const assert=require("node:assert/strict");
const {decoder,packets}=require("./ble-offline.js");
const delivered=[];
const parse=decoder(data=>delivered.push([...data]));
function notify(bytes){
  const chunk=Uint8Array.from([0,...bytes,0]);
  parse(new DataView(chunk.buffer,1,bytes.length));
}
// CC2, Note On, running status with and without a new timestamp, Note Off.
notify([128,142,176,2,99,142,144,74,99,76,98,145,77,90,146,128,74,0]);
assert.deepEqual(delivered.splice(0),[[176,2,99],[144,74,99],[144,76,98],[144,77,90],[128,74,0]]);
notify([138,144,240,125,79,80,38,1,65]);
notify([139,2,80,67,9,0,142,247,143,224,0,64]);
assert.deepEqual(delivered.splice(0),[[240,125,79,80,38,1,65,2,80,67,9,0,247],[224,0,64]]);
for(let n=2;n<=128;n++){
  const message=[240,...Array.from({length:n-2},(_,i)=>i%128),247];
  for(const frame of packets(message,8191)){
    assert(frame.length<=20);
    notify(frame);
  }
  assert.deepEqual(delivered.splice(0),[message]);
}
assert.throws(()=>packets([144,74,127],0));
assert.throws(()=>packets([240,255,247],0));
console.log("BLE MIDI packet tests passed");
