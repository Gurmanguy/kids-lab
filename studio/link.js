/* Kids Lab 2.0 · the link with the screen over USB (Web Serial, Chrome or Edge): one JSON line per message (contracts/usb-protocol.md).
   Live: a change in the studio goes to the screen about a second later; drawings made on the screen come back at once. */
(function(root){
const L={port:null, open:false, buf:"", waiters:[], busy:false, onMsg:null, onState:null, lastPong:0, state:"off"};
const CRC=(()=>{ const t=new Uint32Array(256); for(let n=0;n<256;n++){ let c=n; for(let k=0;k<8;k++) c=c&1?0xEDB88320^(c>>>1):c>>>1; t[n]=c>>>0; } return t; })();
const crc32=b=>{ let c=0xFFFFFFFF; for(const x of b) c=CRC[(c^x)&255]^(c>>>8); return (c^0xFFFFFFFF)>>>0; };
function setState(s){ if(L.state===s) return; L.state=s; L.onState&&L.onState(s); }
async function readLoop(){
  const dec=new TextDecoder();
  while(L.open && L.port.readable){ const r=L.port.readable.getReader(); L.reader=r;
    try{ for(;;){ const {value,done}=await r.read(); if(done) break; L.buf+=dec.decode(value);
        let i; while((i=L.buf.indexOf("\n"))>=0){ const line=L.buf.slice(0,i).trim(); L.buf=L.buf.slice(i+1); if(!line.startsWith("{")) continue; let m; try{ m=JSON.parse(line); }catch(e){ continue; }
          if(m.t==="art"||m.t==="play"||m.t==="boot"||m.t==="log"){ L.onMsg&&L.onMsg(m); continue; }   // the screen speaks on its own: a cell drawn, a restart
          if(m.t==="pong"){ L.lastPong=Date.now(); setState("live"); }
          const w=L.waiters.shift(); if(w) w(m); else L.onMsg&&L.onMsg(m); } } }
    catch(e){ } finally{ try{ r.releaseLock(); }catch(e){} }
    if(!L.open) break; await new Promise(r=>setTimeout(r,200)); }
}
function req(obj, ms=3000){ return new Promise((res,rej)=>{ let done=false; const w=m=>{ if(done) return; done=true; res(m); }; L.waiters.push(w);
  setTimeout(()=>{ if(done) return; done=true; const i=L.waiters.indexOf(w); if(i>=0) L.waiters.splice(i,1); rej("timeout"); }, ms);
  const wr=L.port.writable.getWriter(); wr.write(new TextEncoder().encode(JSON.stringify(obj)+"\n")).finally(()=>wr.releaseLock()); }); }
async function connect(ask){
  if(!("serial" in navigator)) throw "noserial";
  if(!L.port){ const ps=await navigator.serial.getPorts(); L.port=ps.find(p=>p.getInfo().usbVendorId===0x303A)||ps[0]||null; }
  if(!L.port){ if(!ask) throw "offline"; L.port=await navigator.serial.requestPort({filters:[{usbVendorId:0x303A}]}); }
  if(!L.open){ await L.port.open({baudRate:115200, bufferSize:16384}); L.open=true;
    try{ await L.port.setSignals({requestToSend:false}); await L.port.setSignals({dataTerminalReady:false}); }catch(e){}   // closing the tab must not restart the screen
    readLoop(); }
  let hi=null; for(let k=0;k<8&&!hi;k++){ try{ hi=await req({t:"hello"},700); }catch(e){} }
  if(!hi||hi.t!=="hello") throw "nohello";
  L.info=hi; L.lastPong=Date.now(); setState("live");
  if(!L.pinger) L.pinger=setInterval(async()=>{ if(!L.open||L.busy) return; try{ await req({t:"ping"},1500); }catch(e){} if(Date.now()-L.lastPong>5000) setState("lost"); }, 2000);
  navigator.serial.addEventListener("disconnect",()=>{ L.open=false; setState("off"); });
  return hi;
}
// one file to the screen: put, chunks of 512 bytes, done; live = no receive screens, the world restarts with a short note
async function sendFile(f, live){
  if(!L.open) throw "offline"; L.busy=true;
  try{ const data=new TextEncoder().encode(JSON.stringify(f));
    let r=await req({t:"put",id:f.id,size:data.length,crc:crc32(data),live:!!live}); if(r.t!=="ready") throw r.code||"put";
    for(let i=0;i*512<data.length;i++){ let bin=""; for(const b of data.subarray(i*512,(i+1)*512)) bin+=String.fromCharCode(b); r=await req({t:"chunk",i,data:btoa(bin)}); if(r.t!=="ack") throw r.code||"chunk"; }
    r=await req({t:"done",id:f.id},10000); if(r.t!=="saved") throw r.code||"done"; L.lastPong=Date.now(); setState("live"); return r; }
  finally{ L.busy=false; }
}
async function ask(obj, ms){ if(!L.open) throw "offline"; L.busy=true; try{ return await req(obj, ms||4000); } finally{ L.busy=false; } }
root.KLLink={L, connect, sendFile, ask, crc32, get state(){ return L.state; }};
})(window);
