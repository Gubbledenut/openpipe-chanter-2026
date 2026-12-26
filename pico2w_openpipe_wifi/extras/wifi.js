// Only embedded in the chanter. Never replace the browser Web MIDI API.
(() => {
  const id="op-wifi";
  connect.hidden=true;
  byId("chanter-guide").textContent="Connected directly over Wi-Fi. Tap the speaker to play.";
  const socket=new WebSocket("ws://"+location.hostname+":81/","arduino");
  socket.binaryType="arraybuffer";
  const input={id,name:"OpenPipe Pico 2W Wi-Fi",state:"connected"};
  const localOutput={...input,send(bytes){socket.send(Uint8Array.from(bytes))}};
  let closed=false;
  let timer=setTimeout(lost,6000);
  function lost(){
    if(closed)return;
    closed=true;
    clearTimeout(timer);
    socket.close();
    if(midi)selectDevice("");
    status.textContent="Wi-Fi disconnected. Rejoin OpenPipe Pico 2W and reload this page.";
    connect.hidden=false;
    connect.disabled=false;
    connect.textContent="Reconnect Wi-Fi";
  }
  connect.addEventListener("click",event=>{
    event.stopImmediatePropagation();
    location.reload();
  },true);
  socket.onerror=socket.onclose=lost;
  socket.onopen=()=>{
    if(closed)return;
    midi={inputs:new Map([[id,input]]),outputs:new Map([[id,localOutput]])};
    refreshPorts();
  };
  socket.onmessage=({data})=>{
    if(closed)return;
    const packet=new Uint8Array(data);
    if(packet.length!==4){
      input.onmidimessage({target:input,data:packet});
      return;
    }
    clearTimeout(timer);
    timer=setTimeout(lost,1800);
    if(!deviceState || inputId!==id)return;
    const [note,cc,touchOK,badPressure]=packet;
    byId("op-health").textContent=!touchOK?"MPR121 unavailable. Check wiring and address 0x5A.":
      badPressure?"Breath input outside its rest range. Check the sensor, then reselect Breath.":"";
    liveNote=note<128?note:null;
    picoExpression=cc/127;
    latestBreathOn=cc>0 && !!touchOK;
    renderLive();
  };
  document.addEventListener("visibilitychange",()=>{
    if(document.hidden){speakerOn=false;renderLive()}
  });
  window.addEventListener("pagehide",lost);
})();
