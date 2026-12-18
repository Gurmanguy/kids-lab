/* Kids Lab 2.0 · the world file the screen gets (template "world", contracts/world-format.md):
   the program (the engine's tree, variables by number, texts by number), the kid's drawings, and every Hebrew text as a 1-bit
   picture (the screen has no Hebrew font). The same world always makes the same file. */
(function(root){
const FILEMAX=49152, KINDS=["player","food","wall","enemy","coin"];
function fnv(str){ let h=0x811c9dc5; for(const c of str){ h^=c.codePointAt(0); h=Math.imul(h,0x01000193)>>>0; } return h; }
const worldId=title=>"w-"+fnv("world:"+title).toString(36).slice(0,8);
// Hebrew text → a 1-bit picture (as 1.0 does for titles and messages)
function textImg(text, px){
  if(typeof document==="undefined") return {w:8,h:8,d:btoa("\0".repeat(8))};
  const c=document.createElement("canvas"), x=c.getContext("2d"), font=`700 ${px}px Rubik, Arial, sans-serif`;
  x.font=font; const w=Math.max(8,Math.min(760, Math.ceil(x.measureText(text).width)+4)), h=Math.ceil(px*1.3);
  c.width=w; c.height=h; x.font=font; x.fillStyle="#fff"; x.textBaseline="middle"; x.direction="rtl"; x.textAlign="right"; x.fillText(text, w-2, h/2+1);
  const d=x.getImageData(0,0,w,h).data, bpr=Math.ceil(w/8), out=new Uint8Array(bpr*h);
  for(let y=0;y<h;y++) for(let i=0;i<w;i++) if(d[(y*w+i)*4+3]>110) out[y*bpr+(i>>3)]|=0x80>>(i&7);
  let bin=""; for(const b of out) bin+=String.fromCharCode(b); return {w,h,d:btoa(bin)};
}
// variable names in the order they first appear (the screen knows variables by this number)
function varNames(prog){ const names=[]; JSON.stringify(prog,(k,v)=>{ if(v&&typeof v==="object"&&(v.op==="var"||v.op==="setVar"||v.op==="changeVar")&&!names.includes(v.name)) names.push(v.name); return v; }); return names; }
// a drawing (12 x 12, "#rrggbb" or null) → 288 bytes: RGB565, little end first; 0xF81F means "nothing here"
function packArt(a){ const b=new Uint8Array(288); for(let i=0;i<144;i++){ let v=0xF81F; const c=a[i]; if(c){ const r=parseInt(c.slice(1,3),16), g=parseInt(c.slice(3,5),16), bl=parseInt(c.slice(5,7),16); v=((r&0xF8)<<8)|((g&0xFC)<<3)|(bl>>3); if(v===0xF81F) v=0xF81E; } b[i*2]=v&255; b[i*2+1]=v>>8; }
  let s=""; for(const x of b) s+=String.fromCharCode(x); return btoa(s); }
function buildWorldFile(prog, art, title, seed){
  title=(String(title||"").trim()||"העולם שלי").slice(0,20);
  const names=varNames(prog), texts=[];
  const conv=v=>{ if(Array.isArray(v)) return v.map(conv); if(!v||typeof v!=="object") return v; const o={};
    for(const [k,x] of Object.entries(v)){ if(k==="id") continue; o[k]=conv(x); }
    if((v.op==="var"||v.op==="setVar"||v.op==="changeVar")){ o.i=names.indexOf(v.name); delete o.name; }
    if(v.op==="text"){ let k=texts.indexOf(String(v.v)); if(k<0){ texts.push(String(v.v)); k=texts.length-1; } o.i=k; delete o.v; }
    if(v.op==="say"&&v.v==null){ let k=texts.indexOf(String(v.text||"")); if(k<0){ texts.push(String(v.text||"")); k=texts.length-1; } o.v={op:"text",i:k}; delete o.text; }
    return o; };
  const program={handlers:(prog.handlers||[]).map(conv)};
  const drawn={}; for(const k of KINDS) if(art&&art[k]) drawn[k]=packArt(art[k]);
  return {formatVersion:1, template:"world", templateVersion:1, id:worldId(title), title, seed:(seed>>>0)||1, vars:names.length, program, art:drawn,
    img:{title:textImg(title,30), text:texts.map(t=>textImg(t,24))}};
}
// the screen's own checks, here first: a file that fails them is never sent
const OPS=new Set(["num","bool","text","join","var","score","lives","count","rand","arith","cmp","and","or","not","touching","posX","posY","tapX","tapY",
  "bg","create","createRand","dir","forward","goRand","remove","tail","setXY","changeXY","speed","score","lives","setVar","changeVar","say","over","win","if","repeat","while"]);
const EVS=new Set(["start","step","every","swipe","tap","touch"]);
function checkWorldFile(f){
  const bad=[], bytes=new TextEncoder().encode(JSON.stringify(f)).length; let nodes=0;
  if(bytes>FILEMAX) bad.push("big");
  if(f.formatVersion!==1||f.template!=="world"||f.templateVersion!==1) bad.push("version");
  if(!/^[a-z0-9-]{1,12}$/.test(f.id)) bad.push("id");
  if(f.program.handlers.length>32) bad.push("many");
  const walk=v=>{ if(Array.isArray(v)) return v.forEach(walk); if(!v||typeof v!=="object") return; if(v.op){ nodes++; if(!OPS.has(v.op)) bad.push("op:"+v.op); } Object.values(v).forEach(walk); };
  for(const h of f.program.handlers){ if(!EVS.has(h.ev)) bad.push("ev:"+h.ev); walk(h.body); }
  if(nodes>900) bad.push("nodes");
  if(f.vars>16) bad.push("vars");
  return {bad:[...new Set(bad)], bytes, nodes};
}
root.KLFile={FILEMAX,worldId,textImg,varNames,packArt,buildWorldFile,checkWorldFile,fnv};
})(typeof window!=="undefined"?window:globalThis);
