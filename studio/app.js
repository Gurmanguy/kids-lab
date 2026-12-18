/* Kids Lab 2.0 · the studio: the workspace (Blockly), the game screen that runs the kid's blocks live, and the guide. */
(function(){
const $=s=>document.querySelector(s), E=window.WorldEngine, KB=window.KLBlocks, KT=window.KLTasks, QA=location.hash==="#selftest";
const esc=s=>String(s).replace(/[&<>"]/g,c=>({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;"}[c]));
let TRACK=new URLSearchParams(location.search).get("track")==="hard"?"hard":"easy", TASKS=KT.build(TRACK), cur=0, DONE=new Set(), hintOn=false;
// ---------- the workspace
KB.install(Blockly);
const theme=Blockly.Theme.defineTheme("kl",{base:Blockly.Themes.Classic,
  componentStyles:{workspaceBackgroundColour:"#f7f7fb",toolboxBackgroundColour:"#ffffff",toolboxForegroundColour:"#1f1b45",flyoutBackgroundColour:"#3a3e52",flyoutForegroundColour:"#ffffff",flyoutOpacity:.97,scrollbarColour:"#c9c5e6",insertionMarkerColour:"#ffffff",insertionMarkerOpacity:.35,cursorColour:"#ffd84d"},
  fontStyle:{family:"Rubik, sans-serif",weight:"500",size:11}});
const ws=Blockly.inject("bw",{toolbox:KB.TOOLBOX,rtl:true,renderer:"thrasos",theme,sounds:false,trashcan:true,maxTrashcanContents:30,
  grid:{spacing:22,length:2,colour:"#dddbea",snap:false},zoom:{controls:false,wheel:true,startScale:.9,maxScale:2,minScale:.4,scaleSpeed:1.12},
  move:{scrollbars:true,drag:true,wheel:false},toolboxPosition:"start"});
// the drawer closes as soon as a block leaves it (the kid sees the workspace at once)
ws.addChangeListener(e=>{ if(e.type===Blockly.Events.BLOCK_CREATE && !QA){ const tb=ws.getToolbox&&ws.getToolbox(); if(tb&&tb.getFlyout()&&tb.getFlyout().isVisible()) tb.clearSelection&&tb.clearSelection(); } });
let prog={handlers:[]}, compileT=0;
ws.addChangeListener(e=>{ if(e.isUiEvent) return; clearTimeout(compileT); compileT=setTimeout(compile, QA?0:120); });
function compile(){ prog=KB.toProgram(ws); if(running||everRan) restart(running); }
// ---------- the game screen
const cv=$("#cv"), cx=cv.getContext("2d"), TS=24;   // 20 x 11 tiles of 24 px on a 480 x 264 canvas
let S=E.newWorld(2026), ST=KT.newStats(), running=false, everRan=false, timer=0, inputQ=[], seed=2026;
const BGS={jungle:["#1f5e3a","#246b42"],desert:["#e3bd78","#dcb26a"],night:["#15123a","#1b1747"],sea:["#0b5b8c","#0d6699"]};
function draw(){
  const [a,b]=BGS[S.bg]||BGS.jungle; for(let y=0;y<E.H;y++) for(let x=0;x<E.W;x++){ cx.fillStyle=(x+y)%2?a:b; cx.fillRect(x*TS,y*TS,TS,TS); }
  if(S.bg==="night"){ cx.fillStyle="rgba(255,255,255,.6)"; for(let i=0;i<30;i++) cx.fillRect((i*97)%480,(i*53)%264,2,2); }
  const rr=(x,y,w,h,r,c)=>{ cx.fillStyle=c; cx.beginPath(); cx.roundRect(x,y,w,h,r); cx.fill(); };
  for(const s of S.sprites){ const X=s.x*TS, Y=s.y*TS;
    for(const [tx,ty] of s.trail) rr(tx*TS+3,ty*TS+3,TS-6,TS-6,7,"#5fe0a0");
    if(s.kind==="player"){ rr(X+1,Y+1,TS-2,TS-2,8,"#2bd17e"); const [dx,dy]=E.DIRS[s.dir]; cx.fillStyle="#fff";
      for(const k of [-1,1]){ const ex=X+TS/2+dx*4+(dy?k*5:0), ey=Y+TS/2+dy*4+(dx?k*5:0); cx.beginPath(); cx.arc(ex,ey,3.4,0,7); cx.fill(); cx.fillStyle="#1d1b3a"; cx.beginPath(); cx.arc(ex+dx*1.2,ey+dy*1.2,1.7,0,7); cx.fill(); cx.fillStyle="#fff"; } }
    else if(s.kind==="food"){ cx.fillStyle="#ff4d5e"; cx.beginPath(); cx.arc(X+12,Y+13,8,0,7); cx.fill(); cx.fillStyle="#3fae5a"; cx.fillRect(X+11,Y+2,3,5); }
    else if(s.kind==="wall"){ rr(X+2,Y+3,TS-4,TS-5,6,"#8d93a6"); rr(X+5,Y+5,8,5,3,"#b4b9c8"); }
    else if(s.kind==="enemy"){ cx.fillStyle="#9b59d0"; cx.beginPath(); cx.arc(X+12,Y+11,9,Math.PI,0); cx.lineTo(X+21,Y+21); cx.lineTo(X+3,Y+21); cx.fill(); cx.fillStyle="#fff"; cx.fillRect(X+7,Y+9,3,4); cx.fillRect(X+14,Y+9,3,4); }
    else if(s.kind==="coin"){ cx.fillStyle="#ffd84d"; cx.beginPath(); cx.arc(X+12,Y+12,8,0,7); cx.fill(); cx.strokeStyle="#b07800"; cx.lineWidth=2; cx.stroke(); } }
  $("#sScore").textContent="נקודות "+S.score; $("#sLives").textContent="♥".repeat(Math.min(S.lives,6))||"♡";
  $("#ov").classList.toggle("show",S.over||S.won); $("#ov").textContent=S.won?"ניצחת!":S.over?"סוף המשחק":"";
}
function tick(){ const before=KT.snap(S), ev=E.step(S,prog,inputQ.shift()||null); KT.addStats(ST,S,ev,before);
  if(ev.msg){ const m=$("#msg"); m.textContent=ev.msg; m.classList.add("show"); clearTimeout(m._t); m._t=setTimeout(()=>m.classList.remove("show"),1500); }
  draw(); renderGoals(); if(S.over||S.won) stop(); }
function start(){ if(S.over||S.won) restart(false); running=true; everRan=true; clearInterval(timer); timer=setInterval(tick,1000/E.RATE); runIcon(); }
function stop(){ running=false; clearInterval(timer); runIcon(); }
function restart(go){ stop(); S=E.newWorld(seed); ST=KT.newStats(); inputQ=[]; if(go!==false) start(); else { E.step(S,{handlers:prog.handlers.filter(h=>h.ev==="start")},null); S.steps=0; draw(); } }
function runIcon(){ $("#runBtn").classList.toggle("on",running); $("#runBtn").innerHTML=running?'<svg viewBox="0 0 24 24"><rect x="6" y="6" width="12" height="12" rx="2" fill="#fff" stroke="none"/></svg>':'<svg viewBox="0 0 24 24"><path d="M7 5l12 7-12 7z" fill="#fff" stroke="none"/></svg>'; }
$("#runBtn").onclick=()=>running?stop():start(); $("#restartBtn").onclick=()=>restart(true); $("#stepBtn").onclick=()=>{ stop(); if(S.over||S.won) restart(false); tick(); };
$("#bigBtn").onclick=()=>{ cv.requestFullscreen&&cv.requestFullscreen(); };
// swiping on the screen, or the arrow keys
{ let sw=null; cv.addEventListener("pointerdown",e=>{ sw=[e.clientX,e.clientY]; if(!running) start(); });
  cv.addEventListener("pointermove",e=>{ if(!sw) return; const dx=e.clientX-sw[0], dy=e.clientY-sw[1]; if(Math.abs(dx)>18||Math.abs(dy)>18){ inputQ.push(Math.abs(dx)>Math.abs(dy)?(dx>0?"right":"left"):(dy>0?"down":"up")); if(inputQ.length>2) inputQ.shift(); sw=[e.clientX,e.clientY]; } });
  addEventListener("pointerup",()=>{ sw=null; });
  addEventListener("keydown",e=>{ const d={ArrowUp:"up",ArrowDown:"down",ArrowLeft:"left",ArrowRight:"right"}[e.key]; if(!d||e.target.closest(".blocklyWidgetDiv,input")) return; if(document.activeElement&&document.activeElement.closest&&document.activeElement.closest("#bw")) return; e.preventDefault(); inputQ.push(d); if(inputQ.length>2) inputQ.shift(); }); }
// ---------- the guide
function richHow(s){ return esc(s).replace(/\*\*([^*]+)\*\*/g,"<b>$1</b>"); }
function renderGuide(){
  const t=TASKS[cur], g=$("#guide"), N=TASKS.length;
  g.innerHTML=`<div class="gtop"><span class="gstep">שלב ${t.n} מתוך ${N}</span><span class="dots">${TASKS.map((x,i)=>`<button type="button" class="${i===cur?"n":""} ${DONE.has(x.n)?"d":""}" data-go="${i}" title="${esc(x.title)}"></button>`).join("")}</span></div>
    <h3 class="gt">${esc(t.title)}</h3>
    <div class="learn">${t.learn.map(([c,l])=>`<span class="${l===2?"l2":""}">${esc(c)} · רמה ${l}</span>`).join("")}</div>
    <p class="how">${TRACK==="hard"?esc(t.task):richHow(t.how||t.task)}</p>
    <div class="goals" id="goals"></div>
    <div class="hint ${hintOn?"show":""}" id="hint">${TRACK==="hard"?richHow(t.how||""):"גרור את הבלוקים מהקטגוריות. בלוק מתחבר כשהוא קרוב מספיק: תראה איפה הוא ייכנס. ▶ מריץ את העולם."}</div>
    <div class="grow"><button type="button" class="biti" id="bitiBtn">${hintOn?"סגור רמז":"ביטי, עזרה"}</button>
      <span class="nav"><button type="button" id="prevBtn" ${cur===0?"disabled":""} aria-label="הקודם"><svg viewBox="0 0 24 24"><path d="M9 6l6 6-6 6"/></svg></button>
      <button type="button" class="next" id="nextBtn" ${cur>=N-1?"disabled":""}>הבא <svg viewBox="0 0 24 24" style="display:inline;vertical-align:-3px"><path d="M15 6l-6 6 6 6"/></svg></button></span></div>`;
  g.querySelectorAll("[data-go]").forEach(b=>b.onclick=()=>goTask(+b.dataset.go));
  $("#prevBtn").onclick=()=>goTask(cur-1); $("#nextBtn").onclick=()=>goTask(cur+1); $("#bitiBtn").onclick=()=>{ hintOn=!hintOn; renderGuide(); };
  renderGoals(); progress();
}
function renderGoals(){ const t=TASKS[cur], done=t.goals.map(x=>!!x.test(ST)), box=$("#goals"); if(!box) return;
  box.innerHTML=t.goals.map((x,i)=>`<div class="goal ${done[i]?"ok":""}"><span class="bx"></span>${esc(x.t)}</div>`).join("");
  const all=done.every(Boolean); $("#guide").classList.toggle("done",all); if(all&&!DONE.has(t.n)){ DONE.add(t.n); progress(); $("#guide").querySelectorAll("[data-go]")[cur].classList.add("d"); } }
function progress(){ $("#pn").textContent=`${DONE.size}/${TASKS.length}`; $("#pfill").style.width=(DONE.size/TASKS.length*100)+"%"; }
function goTask(i){ if(i<0||i>=TASKS.length) return; cur=i; hintOn=false; ST=KT.newStats(); renderGuide(); }
function setTrack(t){ TRACK=t; TASKS=KT.build(t); DONE=new Set(); cur=Math.min(cur,TASKS.length-1); document.querySelectorAll("#trk button").forEach(b=>b.setAttribute("aria-pressed",b.dataset.t===t)); renderGuide(); }
$("#trk").addEventListener("click",e=>{ const b=e.target.closest("[data-t]"); if(b&&b.dataset.t!==TRACK) setTrack(b.dataset.t); });
$("#undoBtn").onclick=()=>ws.undo(false); $("#redoBtn").onclick=()=>ws.undo(true);
$("#zinBtn").onclick=()=>ws.zoomCenter(1); $("#zoutBtn").onclick=()=>ws.zoomCenter(-1);
setTrack(TRACK); runIcon(); draw();
// a fresh workspace starts with the event the first task asks for, so the kid sees where blocks go
if(!QA) Blockly.serialization.workspaces.load({blocks:{languageVersion:0,blocks:[{type:"ev_start",x:40,y:40}]}},ws);

/* ---------- self-test (open with #selftest): blocks ↔ program, every task in both tracks, the page */
function selftest(){
  const out=[], fail=[]; const ok=(c,m)=>{ out.push((c?"PASS ":"FAIL ")+m); if(!c) fail.push(m); };
  ok(!!ws && ws.getToolbox().getToolboxItems().length===9, "W1 the workspace opens with its 9 categories");
  ok(Blockly.Msg.NEW_VARIABLE && /[א-ת]/.test(Blockly.Msg.NEW_VARIABLE), "W2 Blockly speaks Hebrew");
  for(const tr of ["easy","hard"]){ const T=KT.build(tr); let prev={handlers:[]};
    for(const t of T){ const tag=`[${tr}] ${t.n} ${t.title}:`, sol=t.solution();
      ws.clear(); Blockly.serialization.workspaces.load(KB.toWorkspaceJson(sol),ws); const back=KB.toProgram(ws);
      ok(KB.plain(back)===KB.plain(sol), tag+" B1 the answer as blocks is the same program (blocks ↔ engine)"+(KB.plain(back)===KB.plain(sol)?"":" GOT "+KB.plain(back).slice(0,300)+" WANT "+KB.plain(sol).slice(0,300)));
      const reach=p=>{ for(let g=0;g<4;g++){ const W=E.newWorld(100+g), st=KT.newStats(); for(let i=0;i<1500&&!W.over&&!W.won;i++){ const b=KT.snap(W); KT.addStats(st,W,E.step(W,p,KT.bot(W,i)),b); if(t.goals.every(x=>x.test(st))) return true; } } return false; };
      ok(reach(back), tag+" C2 the answer, built from blocks, reaches every goal");
      ok(!reach(prev), tag+" C1 the world before this task does not already reach its goals");
      ok(/[א-ת]/.test(t.task)&&t.task.length<=140&&t.goals.every(g=>g.t.length<=30), tag+" C6 Hebrew task, short goals");
      ok(tr==="hard"||!!t.how, tag+" C8 the regular track says how, with the blocks to use");
      prev=sol; } }
  // the same seed and taps give the same game (the screen will run it the same way)
  { const p=KT.build("hard").at(-1).solution(), run=()=>{ const W=E.newWorld(9); const keys=[]; for(let i=0;i<600&&!W.over&&!W.won;i++){ E.step(W,p,KT.bot(W,i)); if(i%25===0) keys.push(E.stateKey(W)); } return keys.join("#"); };
    ok(run()===run(), "D1 the engine is deterministic: the same game twice gives the same states"); }
  // the page: guide, track, controls
  setTrack("easy"); goTask(0); ok($("#guide .gt").textContent===KT.build("easy")[0].title && $("#guide .how b"), "G1 the guide shows the task with its blocks marked");
  $("#nextBtn").click(); ok(cur===1, "G2 'הבא' opens the next task"); $("#prevBtn").click(); ok(cur===0, "G2 the back arrow returns");
  $("#bitiBtn").click(); ok($("#hint").classList.contains("show"), "G3 Biti shows help");
  setTrack("hard"); ok(TASKS.length===9 && !$("#guide .how b"), "G4 the advanced track has 9 tasks and states only the task");
  setTrack("easy");
  ws.clear(); Blockly.serialization.workspaces.load(KB.toWorkspaceJson(KT.build("easy")[3].solution()),ws); compile();
  goTask(3); restart(false); for(let i=0;i<900&&!DONE.has(4);i++){ inputQ=[KT.bot(S,i)].filter(Boolean); tick(); if(S.over||S.won) restart(false); }
  ok(DONE.has(4) && $("#goals .goal.ok"), "G5 playing the world on the screen ticks the task's goal");
  ok(!!$("#sScore").textContent.match(/\d/), "S1 the screen shows the score");
  stop();
  const pre=document.createElement("pre"); pre.id="qaOut"; pre.textContent=`QA ${fail.length?"FAIL":"PASS"} — ${out.length-fail.length}/${out.length} checks passed\n\n`+out.join("\n"); document.body.appendChild(pre);
}
if(QA) setTimeout(()=>{ try{ selftest(); }catch(e){ const pre=document.createElement("pre"); pre.id="qaOut"; pre.textContent="QA CRASH "+e.stack; document.body.appendChild(pre); } },300);
})();
