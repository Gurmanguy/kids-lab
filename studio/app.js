/* Kids Lab 2.0 · the studio: the workspace (Blockly), the game screen that runs the kid's blocks live, and the guide. */
(function(){
const $=s=>document.querySelector(s), E=window.WorldEngine, KB=window.KLBlocks, KT=window.KLTasks, QA=location.hash==="#selftest";
const esc=s=>String(s).replace(/[&<>"]/g,c=>({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;"}[c]));
let TRACK=new URLSearchParams(location.search).get("track")==="hard"?"hard":"easy", TASKS=KT.build(TRACK), cur=0, DONE=new Set(), hintOn=false;
// ---------- the workspace
KB.install(Blockly);
// "אם" and "חבר" grow and shrink with + / − buttons on the block itself (as MakeCode Arcade), instead of Blockly's gear and its window
{ const IC=d=>"data:image/svg+xml,"+encodeURIComponent(`<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 20 20'><!--klpm--><circle cx='10' cy='10' r='8.6' fill='#ffffff' fill-opacity='.25' stroke='#ffffff' stroke-width='1.6'/><path d='${d}' stroke='#ffffff' stroke-width='2.3' stroke-linecap='round'/></svg>`);
  const PLUS=IC("M10 5.6v8.8M5.6 10h8.8"), MINUS=IC("M5.6 10h8.8");
  const state=b=>{ const s=b.saveExtraState&&b.saveExtraState(); return s?JSON.stringify(s):""; };
  const change=(b,fn)=>{ if(b.isInFlyout||!b.workspace||b.workspace.isFlyout) return; const before=state(b); Blockly.Events.setGroup(true);
    try{ fn(); const after=state(b); if(before!==after) Blockly.Events.fire(new (Blockly.Events.get(Blockly.Events.BLOCK_CHANGE))(b,"mutation",null,before,after)); } finally{ Blockly.Events.setGroup(false); } };
  const row=(b,canMinus,plus,minus,tp,tm)=>{ if(b.getInput("KLPM")) b.removeInput("KLPM"); const r=b.appendDummyInput("KLPM");
    const p=new Blockly.FieldImage(PLUS,19,19,"",()=>change(b,plus)); p.setTooltip(tp); r.appendField(p,"KLP");
    if(canMinus){ const m=new Blockly.FieldImage(MINUS,19,19,"",()=>change(b,minus)); m.setTooltip(tm); r.appendField(m,"KLM"); } };
  const noGear=b=>{ try{ if(b.hasIcon(Blockly.icons.IconType.MUTATOR)) b.removeIcon(Blockly.icons.IconType.MUTATOR); }catch(e){} };
  const IF=Blockly.Blocks.controls_if, ifInit=IF.init;
  IF.init=function(){ ifInit.call(this); noGear(this); const b=this, up=b.updateShape_;
    const keep=()=>{ const vc=[null], sc=[null]; for(let i=1;i<=b.elseifCount_;i++){ vc.push(b.getInput("IF"+i).connection.targetConnection); sc.push(b.getInput("DO"+i).connection.targetConnection); }
      return [vc,sc,b.getInput("ELSE")?b.getInput("ELSE").connection.targetConnection:null]; };
    // each case is one header row: "אם [condition] אז" / "אחרת אם [condition] אז", its blocks under it; every added row has its own −
    // (it removes that row and what is inside it; בטל brings it back), and the + at the bottom adds אחרת, then אחרת אם
    const drop=n=>{ const c=b.getInputTargetBlock(n); if(c) c.dispose(false); };
    const removeCase=i=>{ drop("IF"+i); drop("DO"+i); const [vc,sc,ec]=keep(); vc.splice(i,1); sc.splice(i,1); b.elseifCount_--; b.updateShape_(); b.reconnectChildBlocks_(vc,sc,ec); };
    const minus=(fn,tip)=>{ const m=new Blockly.FieldImage(MINUS,19,19,"",()=>change(b,fn)); m.setTooltip(tip); return m; };
    b.setInputsInline(true);
    b.updateShape_=function(){ up.call(b);
      for(const inp of [...b.inputList]) if(/^THEN\d+$/.test(inp.name)||inp.name==="KLPM") b.removeInput(inp.name);
      for(let i=0;i<=b.elseifCount_;i++){ const t=b.appendDummyInput("THEN"+i).appendField("אז"); if(i>0) t.appendField(minus(()=>removeCase(i),"הסר את השורה הזו"),"KLM"+i); b.moveInputBefore("THEN"+i,"DO"+i); }
      if(b.getInput("ELSE")) b.getInput("ELSE").appendField(minus(()=>{ drop("ELSE"); const k=keep(); b.elseCount_=0; b.updateShape_(); b.reconnectChildBlocks_(...k); },"הסר את ״בכל מקרה אחר״"),"KLME");
      const p=new Blockly.FieldImage(PLUS,19,19,"",()=>change(b,()=>{ const k=keep(); if(!b.elseCount_) b.elseCount_=1; else b.elseifCount_++; b.updateShape_(); b.reconnectChildBlocks_(...k); }));
      p.setTooltip("הוסף ״בכל מקרה אחר״, ואז ״אחרת, אם״"); b.appendDummyInput("KLPM").appendField(p,"KLP"); };
    b.updateShape_(); };
  const TJ=Blockly.Blocks.text_join, tjInit=TJ.init;
  TJ.init=function(){ tjInit.call(this); noGear(this); const b=this, up=b.updateShape_;
    b.updateShape_=function(){ up.call(b); row(b, b.itemCount_>2, ()=>{ b.itemCount_++; b.updateShape_(); }, ()=>{ if(b.itemCount_>2){ b.itemCount_--; b.updateShape_(); } }, "הוסף עוד חלק", "הסר את החלק האחרון"); };
    b.updateShape_(); }; }
// the menus: only what a kid needs, in plain Hebrew
Object.assign(Blockly.Msg,{   // the built-in blocks in the same plain Hebrew as ours
  CONTROLS_IF_MSG_IF:"אם",CONTROLS_IF_MSG_THEN:"",CONTROLS_IF_MSG_ELSE:"בכל מקרה אחר",CONTROLS_IF_MSG_ELSEIF:"אחרת, אם",
  CONTROLS_REPEAT_TITLE:"חזור %1 פעמים",CONTROLS_REPEAT_INPUT_DO:"",CONTROLS_WHILEUNTIL_OPERATOR_WHILE:"חזור כל עוד",CONTROLS_WHILEUNTIL_OPERATOR_UNTIL:"חזור עד ש",CONTROLS_WHILEUNTIL_INPUT_DO:"",
  LOGIC_OPERATION_AND:"וגם",LOGIC_OPERATION_OR:"או",LOGIC_NEGATE_TITLE:"לא %1",LOGIC_BOOLEAN_TRUE:"אמת",LOGIC_BOOLEAN_FALSE:"שקר",
  VARIABLES_SET:"קבע %1 ל- %2",MATH_CHANGE_TITLE:"שנה %1 ב- %2",MATH_RANDOM_INT_TITLE:"מספר אקראי בין %1 ל- %2",MATH_MODULO_TITLE:"השארית של %1 ÷ %2",
  TEXT_JOIN_TITLE_CREATEWITH:"חבר",TEXT_CREATE_JOIN_TITLE_JOIN:"חבר"});
Object.assign(Blockly.Msg,{DUPLICATE_BLOCK:"שכפל",DELETE_BLOCK:"מחק",DELETE_X_BLOCKS:"מחק (%1 בלוקים)",CLEAN_UP:"סדר את הבלוקים",DELETE_ALL_BLOCKS:"למחוק את כל %1 הבלוקים?",UNDO:"בטל",REDO:"בצע שוב",NEW_VARIABLE:"משתנה חדש",NEW_VARIABLE_TITLE:"שם המשתנה:",RENAME_VARIABLE_TITLE:"שם חדש לקופסה ״%1״",RENAME_VARIABLE:"שנה שם",DELETE_VARIABLE:"מחק את המשתנה ״%1״"});
for(const id of ["blockComment","blockInline","blockCollapseExpand","blockDisable","blockHelp","collapseWorkspace","expandWorkspace","undoWorkspace","redoWorkspace"]){ try{ Blockly.ContextMenuRegistry.registry.unregister(id); }catch(e){} }
// generous, magnetic snapping: a block joins when it comes near, and the drop place is shown before letting go
Blockly.config.snapRadius=48; Blockly.config.connectingSnapRadius=72; Blockly.config.currentConnectionPreference=24; Blockly.config.bumpDelay=180;
const theme=Blockly.Theme.defineTheme("kl",{base:Blockly.Themes.Classic,
  componentStyles:{workspaceBackgroundColour:"#f7f7fb",toolboxBackgroundColour:"#ffffff",toolboxForegroundColour:"#1f1b45",flyoutBackgroundColour:"#3a3e52",flyoutForegroundColour:"#ffffff",flyoutOpacity:.97,scrollbarColour:"#c9c5e6",insertionMarkerColour:"#ffffff",insertionMarkerOpacity:.35,cursorColour:"#ffd84d"},
  fontStyle:{family:"Rubik, sans-serif",weight:"500",size:11}});
// the puzzle tab tells the type: numbers round (as before), true/false pointed, text square; a slot that takes anything
// wears the tab of what is in it. Two pieces look like they fit only when they really do.
class KLConstants extends Blockly.blockRendering.ConstantProvider{
  init(){ super.init(); const w=this.TAB_WIDTH, h=this.TAB_HEIGHT, T=this.SHAPES.PUZZLE;
    const hex=f=>` l ${-w},${f*h/2} l ${w},${f*h/2}`, sq=f=>` v ${f*2} h ${-w} v ${f*(h-4)} h ${w} v ${f*2}`;
    this.BOOL_TAB={type:T,width:w,height:h,pathDown:hex(1),pathUp:hex(-1)}; this.TEXT_TAB={type:T,width:w,height:h,pathDown:sq(1),pathUp:sq(-1)}; }
  shapeFor(c){ const V=[Blockly.ConnectionType.INPUT_VALUE,Blockly.ConnectionType.OUTPUT_VALUE];
    if(!V.includes(c.type)) return super.shapeFor(c);
    let k=c.getCheck(); if(!k&&c.type===Blockly.ConnectionType.INPUT_VALUE&&c.targetConnection) k=c.targetConnection.getCheck();
    if(k&&k.length===1&&k[0]==="Boolean") return this.BOOL_TAB; if(k&&k.length===1&&k[0]==="String") return this.TEXT_TAB; return this.PUZZLE_TAB; } }
// "אם": every added case ("אחרת, אם" and "בכל מקרה אחר") is its own band: its header row a shade darker, with a light divider above it
class KLDrawer extends Blockly.blockRendering.Drawer{
  draw(){ super.draw(); const b=this.block_; if(b.type!=="controls_if") return; const g=b.getSvgRoot(), I=this.info_;
    g.querySelectorAll(":scope > path.klBand, :scope > path.klDiv").forEach(p=>p.remove());
    let band="", div="";
    for(const row of I.rows){ const els=row.elements||[], hd=els.find(e=>e.input&&/^IF[1-9]/.test(e.input.name)), el=els.find(e=>e.input&&e.input.name==="ELSE");
      const w=hd?I.width-I.startX:el?el.xPos-I.startX:0; if(!w) continue;
      band+=`M ${I.startX} ${row.yPos} h ${w} v ${row.height} h ${-w} z `; div+=`M ${I.startX+3} ${row.yPos} H ${hd?I.width-3:el.xPos} `; }
    if(!band) return; const mk=(cls,d)=>{ const p=Blockly.utils.dom.createSvgElement("path",{class:cls,d}); if(I.RTL) p.setAttribute("transform","scale(-1 1)"); g.insertBefore(p,b.pathObject.svgPath.nextSibling); };
    mk("klDiv",div); mk("klBand",band); } }
class KLRenderer extends Blockly.thrasos.Renderer{ makeConstants_(){ return new KLConstants(); } makeDrawer_(block,info){ return new KLDrawer(block,info); } }
Blockly.blockRendering.register("kl",KLRenderer);
// a variable keeps a whole number (the engine's numbers), so it is a number piece
{ const g=Blockly.Blocks.variables_get, gi=g.init; g.init=function(){ gi.call(this); this.setOutput(true,"Number"); };
  const s=Blockly.Blocks.variables_set, si=s.init; s.init=function(){ si.call(this); this.getInput("VALUE").setCheck("Number"); }; }
// a free workspace: it can always scroll a screen beyond its blocks (so blocks can slide out from under an open drawer)
class KLMetrics extends Blockly.MetricsManager{ getScrollMetrics(wc,v,c){ const m=super.getScrollMetrics(wc,v,c), pad=700/(wc?this.workspace_.scale:1); return {top:m.top-pad,left:m.left-pad,width:m.width+2*pad,height:m.height+2*pad}; } }
Blockly.registry.register(Blockly.registry.Type.METRICS_MANAGER,"klMetrics",KLMetrics,true);
const ws=Blockly.inject("bw",{plugins:{metricsManager:"klMetrics"},media:"vendor/media/",toolbox:KB.TOOLBOX,rtl:true,renderer:"kl",theme,sounds:false,trashcan:true,maxTrashcanContents:30,
  grid:{spacing:22,length:2,colour:"#dddbea",snap:false},zoom:{controls:false,wheel:true,startScale:.9,maxScale:2,minScale:.4,scaleSpeed:1.12},
  move:{scrollbars:true,drag:true,wheel:false},toolboxPosition:"start"});
// the drawer closes as soon as a block leaves it (the kid sees the workspace at once)
ws.addChangeListener(e=>{ if(e.type!==Blockly.Events.BLOCK_MOVE||!e.oldParentId||e.newParentId||e.reason&&!e.reason.includes("bump")&&!e.reason.includes("disconnect")) return;
  const b=ws.getBlockById(e.blockId); if(b&&!b.isShadow()&&["math_number","text","logic_boolean"].includes(b.type)&&!b.getParent()&&ws.getTopBlocks().includes(b)&&!(ws.isDragging&&ws.isDragging()&&Blockly.common.getSelected()===b)) setTimeout(()=>{ if(!b.getParent()&&!b.isDeadOrDying()) b.dispose(false,true); },0); });
// blocks never lie on top of each other. A block dropped loose on another slides to the nearest free place (to the right,
// toward the drawers, only if nothing closer is free); a stack that grew over its neighbour stays put and pushes the
// neighbour aside. It glides there, and one undo takes back the drag and the slide together.
function settle(b, group){
  if(!b||b.isDeadOrDying()||b.workspace!==ws) return; Blockly.renderManagement.triggerQueuedRenders(ws);
  const G=20, tops=ws.getTopBlocks(false).filter(x=>!x.isDeadOrDying()), root=b.getRootBlock();
  const V=new Map(tops.map(x=>{ const r=x.getBoundingRectangle(); return [x,{l:r.left,r:r.right,t:r.top,b:r.bottom}]; }));
  const hit=(a,c)=>a.l<c.r+G&&c.l<a.r+G&&a.t<c.b+G&&c.t<a.b+G, sh=(r,x,y)=>({l:r.l+x,r:r.r+x,t:r.t+y,b:r.b+y});
  const placed=[], queue=[], moves=new Map();
  if(root===b){ queue.push(b); placed.push(...tops.filter(x=>x!==b)); }
  else { placed.push(root); for(const x of tops) if(x!==root) (hit(V.get(x),V.get(root))?queue:placed).push(x); }
  for(let guard=0; queue.length&&guard<80; guard++){ const m=queue.shift(); let r=V.get(m), dx=0, dy=0;
    for(let k=0;k<24;k++){ const o=placed.map(p=>V.get(p)).find(p=>hit(r,p)); if(!o) break;
      const c=[[0,o.b+G-r.t],[0,o.t-G-r.b],[o.l-G-r.r,0],[o.r+G-r.l,0]].map(([x,y])=>({x,y,cost:Math.abs(y)+Math.abs(x)*(x>0?2.5:1)})).sort((p,q)=>p.cost-q.cost);
      const v=c.find(v=>!placed.some(p=>hit(sh(r,v.x,v.y),V.get(p))))||c.find(v=>v.y>0);
      r=sh(r,v.x,v.y); dx+=v.x; dy+=v.y; }
    V.set(m,r); placed.push(m); if(dx||dy) moves.set(m,[dx,dy]); }
  if(!moves.size) return;
  const N=QA?1:9, ease=t=>1-Math.pow(1-t,3); let i=0;
  const step=()=>{ i++; const f=ease(i/N)-ease((i-1)/N); Blockly.Events.setGroup(group||true);
    for(const [m,[x,y]] of moves) if(!m.isDeadOrDying()) m.moveBy(x*f,y*f);
    Blockly.Events.setGroup(false); if(i<N) requestAnimationFrame(step); };
  step(); }
ws.addChangeListener(e=>{ if(e.type!==Blockly.Events.BLOCK_DRAG||e.isStart||QA) return; const b=ws.getBlockById(e.blockId), g=e.group;
  setTimeout(()=>{ if(!(ws.isDragging&&ws.isDragging())) settle(b,g); }, Blockly.config.bumpDelay+90); });
// a block's dropdowns can be opened in the drawer, to see the choices before dragging it out
{ const ed=()=>{ const fl=ws.getToolbox()&&ws.getToolbox().getFlyout(); if(!fl) return; const fw=fl.getWorkspace(); for(const b of fw.getAllBlocks(false)) if(!b.isEditable()) b.setEditable(true); };
  ws.addChangeListener(e=>{ if(e.type===Blockly.Events.TOOLBOX_ITEM_SELECT) setTimeout(ed,0); }); setInterval(ed,400); }
ws.addChangeListener(e=>{ if(e.type===Blockly.Events.BLOCK_CREATE && !QA){ const tb=ws.getToolbox&&ws.getToolbox(); if(tb&&tb.getFlyout()&&tb.getFlyout().isVisible()) tb.clearSelection&&tb.clearSelection(); } });
let prog={handlers:[]}, compileT=0;
ws.addChangeListener(e=>{ if(e.isUiEvent) return; clearTimeout(compileT); compileT=setTimeout(compile, QA?0:120); });
function compile(){ prog=KB.toProgram(ws); if(running||everRan) restart(running); scheduleSend(); }
// ---------- the game screen
const cv=$("#cv"), cx=cv.getContext("2d"), TS=24;   // 20 x 11 tiles of 24 px on a 480 x 264 canvas
let ART={}, S=E.newWorld(2026), ST=KT.newStats(), running=false, everRan=false, timer=0, inputQ=[], seed=2026;
// the drawings of 1.0 (KLArt), turned into pictures once: each world's background, its obstacle, the foods
const AR=window.KLArt, IMG={}; const svgImg=(svg,w,h)=>{ const im=new Image(); im.onload=()=>draw(); im.src="data:image/svg+xml;charset=utf-8,"+encodeURIComponent(`<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 ${w} ${h}" width="${w*4}" height="${h*4}">${svg}</svg>`); return im; };
for(const k of Object.keys(AR.ARENAS)){ IMG["bg_"+k]=svgImg(AR.arenaSVG(k),200,110); IMG["obs_"+k]=svgImg(AR.obstacleSVG(k,0,0),10,10); }
IMG.food=svgImg(`<g transform="translate(1 1) scale(.25)">${AR.FOODS.apple}</g>`,10,10);
const SNAKE=AR.COLORS.cyan;
let cvx=null;
function draw(){
  const bg=IMG["bg_"+(AR.ARENAS[S.bg]?S.bg:"jungle")]; if(bg.complete&&bg.naturalWidth) cx.drawImage(bg,0,0,480,264); else { cx.fillStyle=AR.ARENAS.jungle.a; cx.fillRect(0,0,480,264); }
  drawSprites(cx);
  $("#sScore").textContent=S.score; $("#dTitle").textContent=$("#wname").value||"העולם שלי"; $("#sLives").textContent="♥".repeat(Math.min(S.lives,6))||"♡";
  $("#ov").classList.toggle("show",S.over||S.won); $("#ov").textContent=S.won?"ניצחת!":S.over?"סוף המשחק":"";
}
function drawSprites(cx){
  const rr=(x,y,w,h,r,c)=>{ cx.fillStyle=c; cx.beginPath(); cx.roundRect(x,y,w,h,r); cx.fill(); };
  for(const s of S.sprites){ const X=s.x*TS, Y=s.y*TS;
    for(const [tx,ty] of s.trail) rr(tx*TS+1.7,ty*TS+1.7,TS-3.4,TS-3.4,7,SNAKE);   // the body, as 1.0's snake
    if(ART[s.kind]){ drawArt(cx,ART[s.kind],X,Y,2); continue; }
    if(s.kind==="player"){ rr(X+1.7,Y+1.7,TS-3.4,TS-3.4,7,SNAKE); const [dx,dy]=E.DIRS[s.dir]; cx.fillStyle="#fff";   // 1.0's snake head
      for(const k of [-1,1]){ const ex=X+TS/2+dx*TS*.15+(dy?k*TS*.18:0), ey=Y+TS/2+dy*TS*.15+(dx?k*TS*.18:0); cx.beginPath(); cx.arc(ex,ey,TS*.13,0,7); cx.fill(); cx.fillStyle="#1d1b3a"; cx.beginPath(); cx.arc(ex+dx*1.4,ey+dy*1.4,TS*.06,0,7); cx.fill(); cx.fillStyle="#fff"; } }
    else if(s.kind==="food"){ if(IMG.food.complete) cx.drawImage(IMG.food,X,Y,TS,TS); }
    else if(s.kind==="wall"){ const im=IMG["obs_"+(AR.ARENAS[S.bg]?S.bg:"jungle")]; if(im.complete) cx.drawImage(im,X,Y,TS,TS); }
    else if(s.kind==="enemy"){ cx.fillStyle="#9b59d0"; cx.beginPath(); cx.arc(X+12,Y+11,9,Math.PI,0); cx.lineTo(X+21,Y+21); cx.lineTo(X+3,Y+21); cx.fill(); cx.fillStyle="#fff"; cx.fillRect(X+7,Y+9,3,4); cx.fillRect(X+14,Y+9,3,4); }
    else if(s.kind==="coin"){ cx.fillStyle="#ffd84d"; cx.beginPath(); cx.arc(X+12,Y+12,8,0,7); cx.fill(); cx.strokeStyle="#b07800"; cx.lineWidth=2; cx.stroke(); } }
}
// a 12 x 12 drawing (hex colors or null), at scale px per cell
function drawArt(c,art,X,Y,px){ for(let i=0;i<144;i++){ const col=art[i]; if(!col) continue; c.fillStyle=col; c.fillRect(X+(i%12)*px,Y+Math.floor(i/12)*px,px,px); } }
// the default look of a kind, as a 12 x 12 drawing the kid starts from
function defaultArt(kind){ const c=document.createElement("canvas"); c.width=c.height=24; const keep=[cx,S]; const g=c.getContext("2d");
  const W0=E.newWorld(1); W0.bg="none"; W0.sprites=[{id:1,kind,x:0,y:0,dir:"right",trail:[],tail:0}]; const saved=S; S=W0; const savedCx=cvx; cvx=g; drawSprites(g); cvx=savedCx; S=saved;
  const d=g.getImageData(0,0,24,24).data, out=[]; for(let i=0;i<144;i++){ const x=(i%12)*2+1, y=Math.floor(i/12)*2+1, k=(y*24+x)*4; out.push(d[k+3]>100?"#"+[d[k],d[k+1],d[k+2]].map(v=>v.toString(16).padStart(2,"0")).join(""):null); } return out; }
function tick(){ const before=KT.snap(S), ev=E.step(S,prog,inputQ.shift()||null); KT.addStats(ST,S,ev,before);
  if(ev.msg){ const m=$("#msg"); m.textContent=ev.msg; m.classList.add("show"); clearTimeout(m._t); m._t=setTimeout(()=>m.classList.remove("show"),1500); }
  draw(); renderMem(); renderGoals(); nudge(ev); judge(); if(S.over||S.won) stop(); else if(running&&S.speed!==curSpeed) start(); }
let curSpeed=0;
function start(){ if(S.over||S.won) restart(false); running=true; everRan=true; clearInterval(timer); curSpeed=S.speed; timer=setInterval(tick,1000/S.speed); runIcon(); }
function stop(){ running=false; clearInterval(timer); runIcon(); }
function restart(go){ stop(); S=E.newWorld(seed); ST=KT.newStats(Object.keys(ART)); inputQ=[]; if(go!==false) start(); else { E.step(S,{handlers:prog.handlers.filter(h=>h.ev==="start")},null); S.steps=0; draw(); } }
function runIcon(){ $("#runBtn").classList.toggle("on",running); $("#runBtn").innerHTML=running?'<svg viewBox="0 0 24 24"><rect x="6" y="6" width="12" height="12" rx="2" fill="#fff" stroke="none"/></svg>':'<svg viewBox="0 0 24 24"><path d="M7 5l12 7-12 7z" fill="#fff" stroke="none"/></svg>'; }
$("#runBtn").onclick=()=>{ if(running){ stop(); return; } const t=TASKS[cur]; if(t.predict&&!predicted&&!QA){ const p=$("#pred"); if(p){ p.classList.remove("shake"); void p.offsetWidth; p.classList.add("shake"); } say("קודם תנחש מה יקרה, ואז ▶."); return; } start(); }; $("#restartBtn").onclick=()=>restart(true); $("#stepBtn").onclick=()=>{ stop(); if(S.over||S.won) restart(false); tick(); };
/* ---------- the screen: connect once, then every change goes to it about a second later; drawings come back from it at once */
const LK=window.KLLink, KF=window.KLFile; let sendT=0, sendAgain=false, sending=false;
const worldFile=()=>KF.buildWorldFile(prog, ART, $("#wname").value, seed);
function chip(){ const s=LK.state, b=$("#scrBtn"); b.classList.toggle("on",s==="live"); $("#scrTxt").textContent= sending?"שולח למסך…" : s==="live"?"המסך מחובר · חי" : s==="lost"?"המסך לא עונה" : "חבר את המסך"; }
LK.L.onState=()=>chip();
function scheduleSend(){ if(LK.state!=="live") return; clearTimeout(sendT); sendT=setTimeout(sendNow, 900); }
async function sendNow(){
  if(LK.state!=="live") return; if(sending){ sendAgain=true; return; }
  const f=worldFile(), chk=KF.checkWorldFile(f); if(chk.bad.length){ say("העולם גדול מדי למסך. נסה פחות בלוקים או טקסטים."); return; }
  sending=true; chip(); try{ await LK.sendFile(f,true); }catch(e){ say("השליחה למסך נכשלה. בדוק את הכבל."); } sending=false; chip();
  if(sendAgain){ sendAgain=false; sendNow(); } }
async function connectScreen(){
  try{ $("#scrTxt").textContent="מתחבר…"; await LK.connect(true);
    // drawings made on the screen while the platform was away come back first (the screen's drawing wins), then the world goes to the screen
    try{ const r=await LK.ask({t:"artq",id:worldFile().id}); for(const [k,b64] of Object.entries(r.art||{})) ART[k]=unpackArt(b64); if(Object.keys(r.art||{}).length) afterArt(); }catch(e){}
    say("המסך מחובר! כל שינוי עובר אליו לבד, ותוכל לצייר עליו."); await sendNow(); }
  catch(e){ say(e==="noserial"?"הדפדפן הזה לא מתחבר למסך. פתח ב-Chrome או ב-Edge.":"המסך לא ענה. בדוק שהכבל מחובר, ונסה שוב."); }
  chip(); renderArtBtns(); }
$("#scrBtn").onclick=()=>{ if(LK.state!=="live") connectScreen(); else say("המסך מחובר. כל שינוי בבלוקים או בציורים עובר אליו לבד."); };
const hex565=c=>{ if(c===0xF81F) return null; const r=(c>>11)&31, g=(c>>5)&63, b=c&31; return "#"+[r*255/31,g*255/63,b*255/31].map(v=>Math.round(v).toString(16).padStart(2,"0")).join(""); };
function unpackArt(b64){ const s=atob(b64), a=[]; for(let i=0;i<144;i++) a.push(hex565(s.charCodeAt(i*2)|(s.charCodeAt(i*2+1)<<8))); return a; }
const KIND_HE={player:"השחקן",food:"האוכל",wall:"המכשול",enemy:"האויב",coin:"המטבע"};
// a cell drawn on the screen: the drawing here follows at once
LK.L.onMsg=m=>{
  // play on the screen counts for the goals too: what it reports is added to what the studio has seen
  if(m.t==="play"&&m.id===worldFile().id){ const D=["up","down","left","right"], K=["player","food","wall","enemy","coin"];
    ST.moves=Math.max(ST.moves,m.moves); D.forEach((d,i)=>{ if(m.dirs&(1<<i)) ST.dirs.add(d); }); ST.maxScore=Math.max(ST.maxScore,m.maxScore); ST.maxTail=Math.max(ST.maxTail,m.maxTail);
    ST.maxWalls=Math.max(ST.maxWalls,m.maxWalls); ST.enemyMoves=Math.max(ST.enemyMoves,m.enemyMoves); ST.coins=Math.max(ST.coins,m.coins); K.forEach((k,i)=>{ if(m.made&(1<<i)) ST.made[k]=Math.max(ST.made[k]||0,1); });
    ST.won=ST.won||!!m.won; ST.over=ST.over||!!m.over; ST.bgSet=ST.bgSet||!!m.bgSet; renderGoals(); return; }
  if(m.t!=="art"||m.id!==worldFile().id) return; const a=ART[m.kind]||defaultArt(m.kind); a[m.i]=hex565(m.c); ART[m.kind]=a;
  if(m.kind===aKind) aGrid=a.slice(); ST.art=Object.fromEntries(Object.keys(ART).map(k=>[k,true])); draw(); renderGoals(); if(!$("#art").hidden) renderArt();
  if(!said.has("drew-"+m.kind)){ said.add("drew-"+m.kind); say(`${KIND_HE[m.kind]} מצויר על המסך ✓`); } };
async function drawOnScreen(kind){ if(LK.state!=="live"){ say("חבר את המסך כדי לצייר עליו."); return; } await sendNow(); try{ await LK.ask({t:"draw",id:worldFile().id,kind}); say(`המסך מוכן, צייר עליו את ${KIND_HE[kind]}!`); }catch(e){ say("המסך לא פתח ציור. נסה שוב."); } }
function renderArtBtns(){ const b=$("#aScreen"); if(b){ b.disabled=LK.state!=="live"; b.title=LK.state==="live"?"":"חבר את המסך כדי לצייר עליו"; } }
$("#wname").addEventListener("input",()=>{ scheduleSend(); draw(); });
// swiping on the screen, or the arrow keys
{ let sw=null, moved=false; cv.addEventListener("pointerdown",e=>{ sw=[e.clientX,e.clientY]; moved=false; if(!running) start(); });
  cv.addEventListener("pointermove",e=>{ if(!sw) return; const dx=e.clientX-sw[0], dy=e.clientY-sw[1]; if(Math.abs(dx)>18||Math.abs(dy)>18){ moved=true; inputQ.push(Math.abs(dx)>Math.abs(dy)?(dx>0?"right":"left"):(dy>0?"down":"up")); if(inputQ.length>2) inputQ.shift(); sw=[e.clientX,e.clientY]; } });
  // x and y helpers: the numbers along the edges light up, and the place under the pointer is written below the screen
  $("#axx").innerHTML=Array.from({length:E.W},(_,i)=>`<span>${i}</span>`).join(""); $("#axy").innerHTML=Array.from({length:E.H},(_,i)=>`<span>${i}</span>`).join("");
  cv.addEventListener("mousemove",e=>{ const r=cv.getBoundingClientRect(), x=Math.floor((e.clientX-r.left)/r.width*E.W), y=Math.floor((e.clientY-r.top)/r.height*E.H);
    [...$("#axx").children].forEach((el,i)=>el.classList.toggle("on",i===x)); [...$("#axy").children].forEach((el,i)=>el.classList.toggle("on",i===y));
    const sp=S.sprites.find(s=>s.x===x&&s.y===y); $("#xy").innerHTML=`<b>x ${x}</b> · <i>y ${y}</i>${sp?` · ${({player:"שחקן",food:"אוכל",wall:"מכשול",enemy:"אויב",coin:"מטבע"})[sp.kind]}`:""}`; });
  cv.addEventListener("mouseleave",()=>{ document.querySelectorAll(".axx span,.axy span").forEach(el=>el.classList.remove("on")); $("#xy").textContent="מצביעים על המסך כדי לראות x ו-y"; });
  // a touch that doesn't slide is a tap, at the tile under the finger
  cv.addEventListener("pointerup",e=>{ if(sw&&!moved){ const r=cv.getBoundingClientRect(), x=Math.floor((e.clientX-r.left)/r.width*E.W), y=Math.floor((e.clientY-r.top)/r.height*E.H); inputQ.push(`t:${x},${y}`); if(inputQ.length>2) inputQ.shift(); } });
  addEventListener("pointerup",()=>{ sw=null; });
  addEventListener("keydown",e=>{ const d={ArrowUp:"up",ArrowDown:"down",ArrowLeft:"left",ArrowRight:"right"}[e.key]; if(!d||e.target.closest(".blocklyWidgetDiv,input")) return; if(document.activeElement&&document.activeElement.closest&&document.activeElement.closest("#bw")) return; e.preventDefault(); inputQ.push(d); if(inputQ.length>2) inputQ.shift(); }); }
// ---------- the guide
function richHow(s){ return esc(s).replace(/\*\*([^*]+)\*\*/g,"<b>$1</b>"); }
const BOT='<svg class="bot" viewBox="0 0 52 52" aria-hidden="true"><rect x="8" y="12" width="36" height="30" rx="12" fill="#6A4CFF"/><rect x="14" y="19" width="24" height="14" rx="7" fill="#1F1B45"/><circle cx="21" cy="26" r="3" fill="#9FE8F2"/><circle cx="31" cy="26" r="3" fill="#9FE8F2"/><path d="M21 37q5 3 10 0" stroke="#fff" stroke-width="2" fill="none" stroke-linecap="round"/><line x1="26" y1="12" x2="26" y2="5" stroke="#6A4CFF" stroke-width="3" stroke-linecap="round"/><circle cx="26" cy="5" r="3.5" fill="#FF5FA2"/></svg>';
let goalSeen=[], said=new Set(), predicted=null, judged=null;
function renderGuide(){
  const t=TASKS[cur], g=$("#guide"), N=TASKS.length;
  g.innerHTML=`<div class="tcard" id="tcard">
      <div class="ttop"><span class="ticon"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="#1f1b45" stroke-width="2.4" aria-hidden="true"><circle cx="12" cy="12" r="9"/><circle cx="12" cy="12" r="5"/><circle cx="12" cy="12" r="1.6" fill="#1f1b45"/></svg></span><b>המטרה</b><span class="tcount" id="tcount"></span></div>
      <div class="gtop"><span class="gstep">שלב ${t.n} מתוך ${N}</span><span class="dots">${TASKS.map((x,i)=>`<button type="button" class="${i===cur?"n":""} ${DONE.has(x.n)?"d":""}" data-go="${i}" title="${esc(x.title)}"></button>`).join("")}</span></div>
      <h3 class="gt">${esc(t.title)}</h3>
      <div class="learn">${t.learn.map(([c,l])=>`<span class="${l===2?"l2":""}">${esc(c)} · רמה ${l}</span>`).join("")}</div>
      <p class="how">${TRACK==="hard"?esc(t.task):richHow(t.how||t.task)}</p>
      <div class="goals" id="goals"></div>
      <div class="tdone" id="tdone" hidden><b>המשימה הושלמה!</b>${cur<N-1?'<button type="button" class="tnext" id="tnext">למשימה הבאה ←</button>':'<b>סיימת את העולם!</b>'}</div>
    </div>
    <div class="bitirow">${BOT}<div class="bubble" id="say"></div></div>
    ${t.predict?`<div class="pred ${predicted?"done":""}" id="pred"><div class="phead"><span class="pq" aria-hidden="true">${predicted?"✓":"?"}</span><b>${predicted?"ענית על השאלה":"ענה על השאלה לפני שמריצים!"}</b></div><span class="ptext">${esc(predicted?(judged?(judged===t.predict.right?"ניחשת נכון! ":"לא בדיוק. ")+"מה שקרה: "+t.predict.opts.find(o=>o.id===judged).t:"ניחשת: "+t.predict.opts.find(o=>o.id===predicted).t+". עכשיו ▶ ובדוק."):t.predict.q)}</span>${predicted?"":`<span class="popts">${t.predict.opts.map(o=>`<button type="button" data-guess="${o.id}">${esc(o.t)}</button>`).join("")}</span>`}</div>`:""}
    <div class="hint ${hintOn?"show":""}" id="hint">${TRACK==="hard"?richHow(t.how||""):"גרור בלוקים מהקטגוריות לאזור העבודה. בלוק מתחבר כשהוא קרוב: רואים איפה הוא ייכנס. ▶ מריץ את העולם."}</div>
    <div class="grow"><button type="button" class="biti" id="bitiBtn">${hintOn?"סגור רמז":"ביטי, עזרה"}</button>
      <span class="nav"><button type="button" id="prevBtn" ${cur===0?"disabled":""} aria-label="הקודם"><svg viewBox="0 0 24 24"><path d="M9 6l6 6-6 6"/></svg></button>
      <button type="button" class="next" id="nextBtn" ${cur>=N-1?"disabled":""}>הבא <svg viewBox="0 0 24 24"><path d="M15 6l-6 6 6 6"/></svg></button></span></div>`;
  g.querySelectorAll("[data-go]").forEach(b=>b.onclick=()=>goTask(+b.dataset.go));
  $("#prevBtn").onclick=()=>goTask(cur-1); $("#nextBtn").onclick=()=>goTask(cur+1); const tn=$("#tnext"); if(tn) tn.onclick=()=>goTask(cur+1);
  $("#bitiBtn").onclick=()=>{ hintOn=!hintOn; renderGuide(); };
  g.querySelectorAll("[data-guess]").forEach(b=>b.onclick=()=>{ predicted=b.dataset.guess; say("עכשיו לחץ ▶ ותראה מה קורה."); renderGuide(); });
  goalSeen=t.goals.map(x=>!!x.test(ST)); say(TRACK==="hard"?"המשימה כתובה למעלה. נסה לבד, ואם נתקעת, לחץ עליי.":"הכל כתוב בכרטיס. גרור את הבלוקים המודגשים, ואז ▶.",true);
  renderGoals(); progress();
}
// Biti speaks: the task, a nudge when something in the game shows a missing block, a cheer when a goal ticks
function say(t,quiet){ const b=$("#say"); if(!b) return; b.textContent=t; if(quiet) return; b.classList.remove("glow"); void b.offsetWidth; b.classList.add("glow"); setTimeout(()=>b.classList.remove("glow"),800); }
function nudge(ev){
  const has=(e,f=()=>true)=>prog.handlers.some(h=>h.ev===e&&f(h)), p=S.sprites.find(s=>s.kind==="player");
  const tell=(k,t)=>{ if(said.has(k)) return; said.add(k); say(t); };
  if(ev.input&&String(ev.input).length<6&&!String(ev.input).startsWith("t:")&&!has("swipe")) tell("swipe","החלקת, ולא קרה כלום. איזה אירוע מקשיב להחלקה?");
  if(ev.input&&String(ev.input).startsWith("t:")&&!has("tap")) tell("tap","נגעת במסך, ולא קרה כלום. יש אירוע לנגיעה בשליטה.");
  if(p&&S.steps===15&&!ev.moved&&!has("step")) tell("still","השחקן עומד במקום. מה יזיז אותו בכל צעד?");
  if(p&&S.sprites.some(s=>s.kind==="food"&&s.x===p.x&&s.y===p.y)&&!has("touch",h=>h.a==="player"&&h.b==="food")) tell("food","השחקן נגע באוכל ולא קרה כלום. איזה בלוק חסר?");
  if(ev.over) tell("over","המשחק נגמר. לחץ ⟲ כדי לנסות שוב.");
}
function confetti(){ if(QA||matchMedia("(prefers-reduced-motion: reduce)").matches) return; const c=$("#tcard"), cols=["#ffd84d","#2bc48a","#ff7a59","#7c6cff","#4cc3ff"];
  for(let i=0;i<28;i++){ const el=document.createElement("i"); el.className="conf"; el.style.left=Math.random()*100+"%"; el.style.background=cols[i%5]; c.append(el);
    el.animate([{transform:"translate(0,0) rotate(0)",opacity:1},{transform:`translate(${(Math.random()-.5)*80}px,${c.offsetHeight+20}px) rotate(${Math.random()*600-300}deg)`,opacity:.9}],{duration:1000+Math.random()*600,delay:Math.random()*200,easing:"cubic-bezier(.2,.6,.4,1)"}).onfinish=()=>el.remove(); } }
function renderGoals(){ const t=TASKS[cur], done=t.goals.map(x=>!!x.test(ST)), box=$("#goals"); if(!box) return;
  box.innerHTML=t.goals.map((x,i)=>`<div class="goal ${done[i]?"ok":""} ${done[i]&&!goalSeen[i]?"just":""}"><span class="bx"></span>${esc(x.t)}</div>`).join("");
  const fresh=done.some((d,i)=>d&&!goalSeen[i]); goalSeen=done; if(fresh&&!done.every(Boolean)) say("יש! עוד מטרה אחת.");
  $("#tcount").textContent=`${done.filter(Boolean).length}/${done.length}`;
  const all=done.every(Boolean); $("#tcard").classList.toggle("all",all); $("#tdone").hidden=!all; $("#guide").classList.toggle("done",all);
  if(all&&!DONE.has(t.n)){ DONE.add(t.n); progress(); $("#guide").querySelectorAll("[data-go]")[cur].classList.add("d"); confetti(); say(cur<TASKS.length-1?"כל הכבוד! המשימה הושלמה. מוכן לבאה?":"בנית עולם שלם! עכשיו הוא שלך."); } }
// the game memory: points, lives and every variable, live; a value that just changed lights up
let memPrev={};
function judge(){ const t=TASKS[cur]; if(!t.predict||!predicted||judged) return; if(S.steps<30&&!S.over&&!S.won) return;
  judged=t.predict.check(ST); say(judged===t.predict.right?"ניחשת נכון! יופי של חשיבה.":"לא בדיוק. שים לב מה קרה באמת, ועכשיו בנה את המשימה."); renderGuide(); }
function renderMem(fresh){ const vn=new Set([...ws.getAllVariables().map(v=>v.name),...Object.keys(S.vars)]);
  const items=[["נקודות",S.score],["חיים",S.lives],...[...vn].sort((a,b)=>a.localeCompare(b,"he")).map(k=>[k,S.vars[k]|0,1])];
  $("#mem").innerHTML=items.map(([n,v,isVar])=>`<span class="${isVar?"v":""} ${memPrev[n]!==undefined&&memPrev[n]!==v||fresh&&n===lastVar?"hl":""}" ${isVar?'title="משתנה: קופסה עם מספר"':""}>${isVar?BOXI:""}${esc(n)}<b>${esc(v)}</b></span>`).join(""); memPrev=Object.fromEntries(items.map(([n,v])=>[n,v])); }
const BOXI='<svg viewBox="0 0 16 16" width="11" height="11" aria-hidden="true"><path d="M2 5.5 8 2.5l6 3v6l-6 3-6-3z" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linejoin="round"/><path d="M2 5.5l6 3 6-3M8 8.5v6" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linejoin="round"/></svg>';
function progress(){ $("#pn").textContent=`${DONE.size}/${TASKS.length}`; $("#pfill").style.width=(DONE.size/TASKS.length*100)+"%"; }
function goTask(i){ if(i<0||i>=TASKS.length) return; cur=i; hintOn=false; said=new Set(); predicted=null; judged=null; ST=KT.newStats(Object.keys(ART)); renderGuide(); const t=TASKS[cur]; if(!QA && t.draws && t.draws.length && window.KLLink && KLLink.state==="live") drawOnScreen(t.draws[0]); }
function setTrack(t){ TRACK=t; TASKS=KT.build(t); DONE=new Set(); cur=Math.min(cur,TASKS.length-1); document.querySelectorAll("#trk button").forEach(b=>b.setAttribute("aria-pressed",b.dataset.t===t)); renderGuide(); }
$("#trk").addEventListener("click",e=>{ const b=e.target.closest("[data-t]"); if(b&&b.dataset.t!==TRACK) setTrack(b.dataset.t); });
$("#undoBtn").onclick=()=>ws.undo(false); $("#redoBtn").onclick=()=>ws.undo(true);
// undo / redo look off when there is nothing to take back or bring back
{ const st=()=>{ $("#undoBtn").disabled=!ws.getUndoStack().length; $("#redoBtn").disabled=!ws.getRedoStack().length; }; ws.addChangeListener(()=>setTimeout(st,0)); st(); }
$("#zinBtn").onclick=()=>ws.zoomCenter(1); $("#zoutBtn").onclick=()=>ws.zoomCenter(-1);
$("#tidyBtn").onclick=()=>ws.cleanUp(); $("#fitBtn").onclick=()=>ws.zoomToFit();
// the dividers: the column of the game screen and the guide (240-560 px), and the categories (120-260 px)
{ const col=document.querySelector(".col"), relayout=()=>{ Blockly.svgResize(ws); const t=ws.getToolbox(); if(t&&t.position) t.position(); Blockly.svgResize(ws); placeSplit2(); window.dispatchEvent(new Event("resize")); };
  const tbDiv=()=>document.querySelector("#bw .blocklyToolboxDiv");
  function placeSplit2(){ const d=tbDiv(); if(!d) return; const r=d.getBoundingClientRect(), h=$("#bw").getBoundingClientRect(); $("#split2").style.left=(r.left-h.left-4)+"px"; }
  const drag=(el,onMove,onReset)=>{ el.addEventListener("pointerdown",e=>{ e.preventDefault(); el.setPointerCapture(e.pointerId); el.classList.add("on"); document.body.classList.add("resizing");
      const mv=ev=>{ onMove(ev.clientX); }, up=()=>{ el.classList.remove("on"); document.body.classList.remove("resizing"); el.removeEventListener("pointermove",mv); el.removeEventListener("pointerup",up); relayout(); };
      el.addEventListener("pointermove",mv); el.addEventListener("pointerup",up); });
    el.addEventListener("dblclick",()=>{ onReset(); relayout(); }); };
  drag($("#split1"), x=>{ const w=Math.max(240,Math.min(560,Math.round(col.getBoundingClientRect().right-x))); document.documentElement.style.setProperty("--colw",w+"px"); relayout(); }, ()=>document.documentElement.style.removeProperty("--colw"));
  drag($("#split2"), x=>{ const d=tbDiv(); if(!d) return; const w=Math.max(120,Math.min(260,Math.round(d.getBoundingClientRect().right-x))); $("#bw").classList.add("tbset"); $("#bw").style.setProperty("--tbw",w+"px"); relayout(); }, ()=>{ $("#bw").classList.remove("tbset"); });
  setTimeout(placeSplit2,200); addEventListener("resize",()=>setTimeout(placeSplit2,50)); }
// our trash picture sits over Blockly's trash (which does the deleting): it opens up while a block is being dragged
ws.addChangeListener(e=>{ if(e.type===Blockly.Events.BLOCK_DRAG) $("#trash").classList.toggle("drag",!!e.isStart); });
{ const t=ws.trashcan; if(t){ const W=190, M=18;   // the open trash is 190 px wide (see .trash.drag); its whole area, and a little around it, deletes
    t.getClientRect=()=>{ const r=$("#trash").getBoundingClientRect(); if(!r.width) return null; return new Blockly.utils.Rect(r.top-M, r.bottom+M, r.left-M, r.left+W+M); };
    const en=t.onDragEnter.bind(t), ex=t.onDragExit.bind(t), dr=t.onDrop.bind(t);
    t.onDragEnter=d=>{ en(d); $("#trash").classList.add("over"); }; t.onDragExit=d=>{ ex(d); $("#trash").classList.remove("over"); }; t.onDrop=d=>{ dr(d); $("#trash").classList.remove("over"); }; } }
{ const place=()=>{ const t=ws.trashcan; if(!t||!t.svgGroup) return; const r=t.svgGroup.getBoundingClientRect(), h=$("#bw").getBoundingClientRect(); if(!r.width) return;
    $("#trash").style.left=(r.left-h.left+r.width/2-26)+"px"; $("#trash").style.bottom=(h.bottom-r.bottom+r.height/2-26)+"px"; };
  setTimeout(place,300); addEventListener("resize",()=>setTimeout(place,100)); ws.addChangeListener(e=>{ if(e.type===Blockly.Events.VIEWPORT_CHANGE) place(); }); }
/* ---------- ציורים: the kid draws each kind of sprite, 12 x 12; the game draws it that way */
const ART_KINDS=[["player","שחקן"],["food","אוכל"],["wall","מכשול"],["enemy","אויב"],["coin","מטבע"]];
const PAL=["#1d1b3a","#ffffff","#ff4d5e","#ff8a3d","#ffd84d","#2bd17e","#12b5cb","#3f8cff","#6a4cff","#d6336c","#8b5a2b","#8d93a6","#5fe0a0","#ffb3c7","#b4245b",null];
let aKind="player", aCol=PAL[2], aTool="pen", aGrid=null;
function artThumb(kind){ const c=document.createElement("canvas"); c.width=c.height=24; const g=c.getContext("2d"); if(ART[kind]) drawArt(g,ART[kind],0,0,2); else { const sv=S; S=E.newWorld(1); S.sprites=[{id:1,kind,x:0,y:0,dir:"right",trail:[],tail:0}]; drawSprites(g); S=sv; } return c; }
function renderArt(){
  const ak=$("#akinds"); ak.innerHTML=""; for(const [k,he] of ART_KINDS){ const b=document.createElement("button"); b.type="button"; b.className="akind"; b.dataset.kind=k; b.setAttribute("aria-pressed",k===aKind); b.append(artThumb(k), he); b.onclick=()=>{ aKind=k; aGrid=null; renderArt(); }; ak.append(b); }
  if(!aGrid) aGrid=(ART[aKind]||defaultArt(aKind)).slice();
  $("#atools").innerHTML=[["pen","עיפרון"],["erase","מחק"],["fill","דלי"]].map(([t,he])=>`<button type="button" data-tool="${t}" aria-pressed="${t===aTool}">${he}</button>`).join("")+`<button type="button" id="aReset">ציור ההתחלה</button><button type="button" id="aScreen" class="ascreen">✏️ צייר על המסך</button>`;
  $("#aScreen").onclick=()=>drawOnScreen(aKind); renderArtBtns();
  $("#atools").querySelectorAll("[data-tool]").forEach(b=>b.onclick=()=>{ aTool=b.dataset.tool; renderArt(); });
  $("#aReset").onclick=()=>{ delete ART[aKind]; aGrid=null; afterArt(); };
  $("#apal").innerHTML=PAL.map((c,i)=>`<button type="button" data-c="${i}" aria-pressed="${c===aCol}" title="${c?c:"שקוף"}" style="background:${c||"repeating-conic-gradient(#ddd 0 25%,#fff 0 50%) 0 0/10px 10px"}"></button>`).join("");
  $("#apal").querySelectorAll("[data-c]").forEach(b=>b.onclick=()=>{ aCol=PAL[+b.dataset.c]; if(aTool==="erase") aTool="pen"; renderArt(); });
  paintCanvas();
}
function paintCanvas(){ const g=$("#acv").getContext("2d"); g.clearRect(0,0,384,384); drawArt(g,aGrid,0,0,32); g.strokeStyle="rgba(31,27,69,.08)"; for(let i=1;i<12;i++){ g.beginPath(); g.moveTo(i*32,0); g.lineTo(i*32,384); g.moveTo(0,i*32); g.lineTo(384,i*32); g.stroke(); } }
function artAt(i){ const c=aTool==="erase"?null:aCol;
  if(aTool==="fill"){ const from=aGrid[i]; if(from===c) return; const q=[i]; while(q.length){ const j=q.pop(); if(aGrid[j]!==from) continue; aGrid[j]=c; const x=j%12, y=Math.floor(j/12); if(x>0) q.push(j-1); if(x<11) q.push(j+1); if(y>0) q.push(j-12); if(y<11) q.push(j+12); } }
  else aGrid[i]=c;
  ART[aKind]=aGrid.slice(); paintCanvas(); }
function afterArt(){ ST.art=Object.fromEntries(Object.keys(ART).map(k=>[k,true])); renderArt(); draw(); renderGoals(); scheduleSend(); }
{ let down=false; const cell=e=>{ const r=$("#acv").getBoundingClientRect(); const x=Math.floor((e.clientX-r.left)/r.width*12), y=Math.floor((e.clientY-r.top)/r.height*12); return x>=0&&x<12&&y>=0&&y<12?y*12+x:-1; };
  $("#acv").addEventListener("pointerdown",e=>{ down=true; $("#acv").setPointerCapture(e.pointerId); const i=cell(e); if(i>=0) artAt(i); });
  $("#acv").addEventListener("pointermove",e=>{ if(!down||aTool==="fill") return; const i=cell(e); if(i>=0) artAt(i); });
  $("#acv").addEventListener("pointerup",()=>{ if(down){ down=false; afterArt(); } }); }
function codeHTML(src){ return esc(src).replace(/(\/\/.*)$/gm,'<span class="c">$1</span>').replace(/\b(let|for|while|if|else|true|false)\b/g,'<span class="k">$1</span>').replace(/\b(game|sprites|scene|info|controller)\.(\w+)/g,'<span class="f">$1.$2</span>').replace(/\b(\d+)\b/g,'<span class="n">$1</span>').replace(/(&quot;[^&]*&quot;)/g,'<span class="s">$1</span>'); }
function setView(v){ document.querySelectorAll("#tabs [data-v]").forEach(b=>b.setAttribute("aria-pressed",b.dataset.v===v)); $("#art").hidden=v!=="art"; $("#bw").style.display=v==="blocks"?"":"none"; if(v==="art") renderArt(); else Blockly.svgResize(ws); }
// the code: a small panel beside the blocks, updated as the blocks change
function renderCode(){ if($("#codep").hidden) return; const src=KB.toCode(KB.toProgram(ws)); $("#codev").innerHTML=src?codeHTML(src):'<span class="c">// עוד אין בלוקים. גרור בלוק מ״אירועים״ כדי להתחיל.</span>'; }
function showCode(on){ $("#codep").hidden=!on; $("#codeBtn").setAttribute("aria-pressed",on); renderCode(); }
$("#codeBtn").onclick=()=>showCode($("#codep").hidden); $("#codeX").onclick=()=>showCode(false);
ws.addChangeListener(e=>{ if(!e.isUiEvent) renderCode(); });
$("#tabs").addEventListener("click",e=>{ const b=e.target.closest("[data-v]"); if(b) setView(b.dataset.v); });
setTrack(TRACK); runIcon(); draw();
// a drawer never hides a block: when one opens over blocks, the board slides just enough for them to clear it (and back when it
// closes). Over empty space nothing moves; hopping between drawers never slides back and forth; after a block is dragged out of
// a drawer the board stays where it is, so the dropped block does not jump.
{ let shifted=0, keep=false; const tbDiv=()=>document.querySelector("#bw .blocklyToolboxDiv");
  const need=()=>{ const tb=ws.getToolbox(), fl=tb.getFlyout(); if(!fl||!tb.getSelectedItem()||!fl.isVisible()) return 0;
    const tl=tbDiv().getBoundingClientRect().left, W=fl.getWidth(), edge=tl-W, view=$("#bw").getBoundingClientRect(); let n=0;
    for(const b of ws.getTopBlocks(false)){ const r=b.getSvgRoot().getBoundingClientRect(), left=r.left+shifted, right=r.right+shifted;   // where it sits with the board unslid
      if(r.bottom<view.top||r.top>view.bottom||left>=tl||right<=edge) continue; n=Math.max(n,right-edge+14); }
    return Math.round(Math.min(n,W+14)); };
  const go=to=>{ const d=(ws.RTL?-1:1)*(to-shifted), x0=ws.scrollX, t0=performance.now(); shifted=to;
    if(QA){ ws.scroll(x0+d,ws.scrollY); return; }
    const anim=now=>{ const p=Math.min(1,(now-t0)/170), e=1-Math.pow(1-p,3); ws.scroll(x0+d*e,ws.scrollY); if(p<1) requestAnimationFrame(anim); }; requestAnimationFrame(anim); };
  const fix=()=>{ if(ws.isDragging&&ws.isDragging()) return; const tb=ws.getToolbox(), open=!!(tb.getSelectedItem()&&tb.getFlyout()&&tb.getFlyout().isVisible());
    if(!open){ if(keep){ keep=false; shifted=0; return; } if(shifted) go(0); return; }
    const n=need(); if(n>shifted) go(n); };   // while open it only grows, so moving between drawers never rocks the board
  window._klFix=fix; window._klDropped=()=>{ if(shifted) keep=true; }; setInterval(fix,120);   // follows the drawer however it opens or closes
  ws.addChangeListener(e=>{ if(e.type===Blockly.Events.BLOCK_CREATE&&shifted&&!e.isUiEvent) keep=true; if(e.type===Blockly.Events.BLOCK_CREATE||e.type===Blockly.Events.CLICK) setTimeout(fix,0); }); }
{ const mb=document.createElement("button"); mb.type="button"; mb.className="bmenu"; mb.title="אפשרויות"; mb.innerHTML="⋯"; $("#bw").append(mb); let cur=null, hideT=0;
  const place=b=>{ const r=((b.pathObject&&b.pathObject.svgPath)||b.getSvgRoot()).getBoundingClientRect(),   /* the block's own shape, not the stack under it */ host=$("#bw").getBoundingClientRect(); mb.style.top=(r.top-host.top-10)+"px"; mb.style.left=(r.left-host.left-10)+"px"; mb.classList.add("show"); };
  $("#bw").addEventListener("mouseover",e=>{ const g=e.target.closest&&e.target.closest(".blocklyDraggable"); if(!g) return; const b=ws.getBlockById(g.getAttribute("data-id")); if(!b||b.isInFlyout) return; clearTimeout(hideT); cur=b.getRootBlock()===b?b:b; place(b); });
  $("#bw").addEventListener("mouseout",e=>{ if(e.relatedTarget===mb) return; hideT=setTimeout(()=>mb.classList.remove("show"),350); });
  mb.addEventListener("mouseenter",()=>clearTimeout(hideT));
  mb.onclick=e=>{ if(cur&&cur.showContextMenu) cur.showContextMenu(e); mb.classList.remove("show"); };
  ws.addChangeListener(e=>{ if(e.type===Blockly.Events.BLOCK_DRAG||e.type===Blockly.Events.VIEWPORT_CHANGE) mb.classList.remove("show"); }); }
// the chosen block: its name and its options (שכפל, מחק) show in the bottom bar while it is chosen
const chosen=()=>{ const s=Blockly.common.getSelected(); return s&&s.workspace===ws&&s.type&&!s.isDeadOrDying()&&!s.isInFlyout?s:null; };
function selShow(){ const b=chosen(), bar=$("#selbar"); bar.hidden=!b; if(!b) return; $("#selName").textContent=b.toString(26).replace(/[‎‏]/g,""); $("#selDot").style.background=b.getColour(); }
ws.addChangeListener(e=>{ if(e.type===Blockly.Events.SELECTED||e.type===Blockly.Events.BLOCK_DELETE||e.type===Blockly.Events.BLOCK_CHANGE) setTimeout(selShow,0); });
$("#selDup").onclick=()=>{ const s=chosen(); if(!s) return; Blockly.Events.setGroup(true); const n=Blockly.clipboard.paste(s.toCopyData(),ws); Blockly.Events.setGroup(false); if(n){ n.select&&n.select(); settle(n); selShow(); } };
$("#selDel").onclick=()=>{ const s=chosen(); if(!s) return; s.checkAndDelete(); Blockly.common.setSelected(null); selShow(); };
function loadWorld(p){ ws.clear(); Blockly.serialization.workspaces.load(KB.toWorkspaceJson(p),ws); ws.cleanUp(); ws.scrollCenter(); }
// ---------- variables: a box with a name that keeps a number. The drawer says so in one line, offers a big "new variable"
// button, then the three things a box can do, each with a short title; the box itself shows under the game screen, live.
Blockly.FlyoutButton.TEXT_MARGIN_X=16; Blockly.FlyoutButton.TEXT_MARGIN_Y=8; Blockly.FlyoutButton.BORDER_RADIUS=9;
const RL=t=>"\u200F"+t+"\u200F";   // right-to-left marks: a sign at either end stays on the Hebrew side
let lastVar=null;
function varsSorted(){ return ws.getAllVariables().slice().sort((a,b)=>a.name.localeCompare(b.name,"he")); }
ws.registerToolboxCategoryCallback("KL_VARS", w=>{
  const vs=varsSorted(), v=vs.find(x=>x.name===lastVar)||vs[0];
  const L=(text,cls)=>({kind:"label",text:RL(text),"web-class":cls}), gap=g=>({kind:"sep",gap:String(g)});
  const out=[L("משתנה = קופסה עם שם, ששומרת מספר","klvT"),gap(4),L("המספר שבקופסה מופיע מתחת למסך","klvS"),gap(12),
    {kind:"button",text:RL("＋  משתנה חדש"),callbackKey:"KL_NEWVAR","web-class":"klvB"},gap(22)];
  if(!v){ out.push(L("עוד אין משתנים. צור אחד, למשל ״אורך״","klvE")); return out; }
  const F=x=>({VAR:{id:x.getId(),name:x.name,type:""}}), N=n=>({shadow:{type:"math_number",fields:{NUM:n}}});
  out.push(L("1 · שים מספר בקופסה","klvH"),gap(6),{kind:"block",type:"variables_set",fields:F(v),inputs:{VALUE:N(0)}},gap(18),
    L("2 · הוסף לקופסה. מינוס מוריד","klvH"),gap(6),{kind:"block",type:"math_change",fields:F(v),inputs:{DELTA:N(1)}},gap(18),
    L("3 · מה יש בקופסה: גרור לחריץ","klvH"),gap(6));
  for(const x of vs) out.push({kind:"block",type:"variables_get",fields:F(x)},gap(8));
  return out; });
// Blockly leaves a drawer's buttons on the left when the drawer keeps its width; on a right-to-left page they belong on the right
{ const fl=ws.getToolbox().getFlyout(), show=fl.show.bind(fl);
  fl.show=function(c){ show(c); const W=fl.getWidth()/fl.getWorkspace().scale; for(const b of fl.buttons_||[]) b.moveTo(W-b.width-fl.MARGIN-fl.tabWidth_, b.getPosition().y); }; }
// naming a box: a small window with ideas and a preview of how it shows under the screen (also used when renaming)
function askName({title, def, onOk}){
  const d=$("#vdlg"), inp=$("#vname"), err=$("#verr"), prev=()=>{ $("#vpn").textContent=inp.value.trim()||"…"; err.textContent=""; };
  $("#vtitle").textContent=title; inp.value=def||""; prev(); d.hidden=false; setTimeout(()=>{ inp.focus(); inp.select(); },30);
  const close=()=>{ d.hidden=true; d.onkeydown=null; $("#vform").onsubmit=null; };
  inp.oninput=prev; $("#vsug").onclick=e=>{ const b=e.target.closest("button"); if(b){ inp.value=b.textContent; prev(); inp.focus(); } };
  $("#vno").onclick=()=>{ close(); onOk(null); }; d.onkeydown=e=>{ if(e.key==="Escape"){ close(); onOk(null); } };
  d.onclick=e=>{ if(e.target===d){ close(); onOk(null); } };
  $("#vform").onsubmit=e=>{ e.preventDefault(); const n=inp.value.trim().replace(/\s+/g," ");
    const bad=!n?"צריך שם לקופסה.":/[^א-תa-zA-Z0-9 _]/.test(n)?"רק אותיות, מספרים ורווח.":["נקודות","חיים"].includes(n)?"השם הזה כבר של המשחק. בחר שם אחר.":
      ws.getAllVariables().some(v=>v.name===n&&n!==def)?`כבר יש קופסה בשם ״${n}״.`:"";
    if(bad){ err.textContent=bad; inp.focus(); return; } close(); onOk(n); }; }
Blockly.dialog.setPrompt((msg,def,cb)=>askName({title:/״/.test(msg)?msg:"שם חדש", def, onOk:cb}));
function newVar(){ askName({title:"משתנה חדש", def:"", onOk:n=>{ if(!n) return; ws.createVariable(n); lastVar=n; const tb=ws.getToolbox(), it=tb.getToolboxItems().find(i=>i.getName&&i.getName()==="משתנים");
  if(it){ if(tb.getSelectedItem()!==it) tb.setSelectedItem(it); else tb.refreshSelection(); }   /* choosing the open category again would close it */ renderMem(true); say(`יש קופסה בשם ״${n}״! רואים אותה מתחת למסך, עם 0.`); } }); }
ws.registerButtonCallback("KL_NEWVAR", newVar);
ws.addChangeListener(e=>{ if([Blockly.Events.VAR_CREATE,Blockly.Events.VAR_DELETE,Blockly.Events.VAR_RENAME].includes(e.type)) renderMem();
  if(e.type===Blockly.Events.TOOLBOX_ITEM_SELECT){ const it=ws.getToolbox().getSelectedItem(); $("#mem").classList.toggle("pulse", !!(it&&it.getName&&it.getName()==="משתנים")); } });
// a fresh workspace starts with the event the first task asks for, so the kid sees where blocks go
if(!QA) Blockly.serialization.workspaces.load({blocks:{languageVersion:0,blocks:[{type:"ev_start",x:40,y:40}]}},ws);

/* ---------- self-test (open with #selftest): blocks ↔ program, every task in both tracks, the page */
const f3vars=f=>f.vars===2 && !JSON.stringify(f.program).includes("מטבעות");
function selftest(){
  const out=[], fail=[]; const ok=(c,m)=>{ out.push((c?"PASS ":"FAIL ")+m); if(!c) fail.push(m); };
  ok(!!ws && ws.getToolbox().getToolboxItems().length===10, "W1 the workspace opens with its 10 categories");
  ok(Blockly.Msg.NEW_VARIABLE && /[א-ת]/.test(Blockly.Msg.NEW_VARIABLE), "W2 Blockly speaks Hebrew");
  for(const tr of ["easy","hard"]){ const T=KT.build(tr); let prev={handlers:[]}, prevArt=[];
    for(const t of T){ const tag=`[${tr}] ${t.n} ${t.title}:`, sol=t.solution();
      loadWorld(sol); const back=KB.toProgram(ws);
      ok(KB.plain(back)===KB.plain(sol), tag+" B1 the answer as blocks is the same program (blocks ↔ engine)"+(KB.plain(back)===KB.plain(sol)?"":" GOT "+KB.plain(back).slice(0,300)+" WANT "+KB.plain(sol).slice(0,300)));
      const reach=(p,art)=>{ for(let g=0;g<4;g++){ const W=E.newWorld(100+g), st=KT.newStats(art); for(let i=0;i<1500&&!W.over&&!W.won;i++){ const b=KT.snap(W); KT.addStats(st,W,E.step(W,p,KT.bot(W,i)),b); if(t.goals.every(x=>x.test(st))) return true; } } return false; };
      ok(reach(back,t.art), tag+" C2 the answer, built from blocks, reaches every goal");
      ok(!reach(prev,prevArt), tag+" C1 the world before this task does not already reach its goals");
      ok(/[א-ת]/.test(t.task)&&t.task.length<=140&&t.goals.every(g=>g.t.length<=30), tag+" C6 Hebrew task, short goals");
      ok(tr==="hard"||!!t.how, tag+" C8 the regular track says how, with the blocks to use");
      prev=sol; prevArt=t.art; } }
  // the same seed and taps give the same game (the screen will run it the same way)
  { const p=KT.build("hard").at(-1).solution(), run=()=>{ const W=E.newWorld(9); const keys=[]; for(let i=0;i<600&&!W.over&&!W.won;i++){ E.step(W,p,KT.bot(W,i)); if(i%25===0) keys.push(E.stateKey(W)); } return keys.join("#"); };
    ok(run()===run(), "D1 the engine is deterministic: the same game twice gives the same states"); }
  // every block turns into the engine's program and back the same way (a program that uses every kind of block)
  { const N=v=>({op:"num",v}), all={handlers:[
      {id:"a",ev:"start",body:[{op:"bg",name:"space"},{op:"create",kind:"player",x:N(1),y:N(2)},{op:"createRand",kind:"coin"},{op:"speed",n:N(7)},{op:"setVar",name:"ק",v:{op:"rand",a:N(1),b:N(6)}},
        {op:"while",until:true,cond:{op:"cmp",o:">=",a:{op:"var",name:"ק"},b:N(9)},body:[{op:"changeVar",name:"ק",v:{op:"arith",o:"%",a:N(7),b:N(4)}}]},{op:"repeat",n:N(2),body:[{op:"createRand",kind:"wall"}]}]},
      {id:"b",ev:"tap",body:[{op:"setXY",sel:"player",x:{op:"tapX"},y:{op:"tapY"}},{op:"changeXY",sel:"player",axis:"y",n:N(-1)},{op:"say",v:{op:"join",a:{op:"text",v:"y "},b:{op:"posY",sel:"player"}}}]},
      {id:"c",ev:"swipe",body:[{op:"dir",sel:"player",dir:"swipe"}]},
      {id:"d",ev:"every",n:3,body:[{op:"setXY",sel:"coin",x:{op:"posX",sel:"player"},y:N(0)},{op:"goRand",sel:"wall"}]},
      {id:"e",ev:"step",body:[{op:"forward",sel:"player"},{op:"if",cases:[{cond:{op:"or",a:{op:"touching",a:"player",b:"coin"},b:{op:"not",a:{op:"bool",v:true}}},body:[{op:"score",n:{op:"arith",o:"*",a:N(2),b:N(3)}}]},{cond:{op:"and",a:{op:"cmp",o:"<",a:{op:"lives"},b:N(1)},b:{op:"cmp",o:"!=",a:{op:"count",kind:"wall"},b:N(0)}},body:[{op:"over"}]}],else:[{op:"tail",sel:"player",n:{op:"arith",o:"-",a:{op:"score"},b:N(1)}}]}]},
      {id:"f",ev:"touch",a:"player",b:"wall",body:[{op:"lives",n:N(-1)},{op:"remove",sel:"other"},{op:"win"}]}]};
    loadWorld(all); const back=KB.toProgram(ws);
    { const g=KB.plain(back), w=KB.plain(all); let i=0; while(i<g.length&&g[i]===w[i]) i++; ok(g===w, "B2 every kind of block turns into the same program and back"+(g===w?"":" AT "+i+" GOT …"+g.slice(Math.max(0,i-80),i+120)+" WANT …"+w.slice(Math.max(0,i-80),i+120))); }
    const W=E.newWorld(5); E.step(W,back,null); E.step(W,back,"t:4,7"); ok(W.msg==="y 6" && W.speed===7 && W.vars["ק"]>=9, "E1 a tap with its place, text, speed and a while loop run in the engine ("+W.msg+")"); }
  // ציורים: drawing the player changes how the game draws it, and ticks the drawing task
  { setView("art"); ok(!$("#art").hidden && document.querySelectorAll(".akind").length===5, "A1 the ציורים tab opens with the 5 kinds to draw");
    aKind="player"; aGrid=null; renderArt(); aCol="#ff8a3d"; aTool="pen"; artAt(0); afterArt();
    ok(ART.player && ART.player[0]==="#ff8a3d", "A2 painting a cell changes the player's drawing");
    setView("blocks"); setTrack("easy"); goTask(1); ok($("#goals .goal.ok"), "A3 the 'draw your player' task ticks once the player is drawn"); delete ART.player; afterArt(); setView("blocks"); }
  { loadWorld(KT.build("hard").at(-1).solution()); const R=ws.getTopBlocks(true).map(b=>b.getBoundingRectangle()); let hit=0;
    for(let i=0;i<R.length;i++) for(let j=i+1;j<R.length;j++){ const a=R[i], b=R[j]; if(a.left<b.right&&b.left<a.right&&a.top<b.bottom&&b.top<a.bottom) hit++; }
    ok(hit===0, `L1 a loaded world's blocks never overlap (${hit} overlaps)`); }
  // D2 the board moves only when it must: a drawer that covers no block moves nothing; one that covers a block slides it just clear,
  // and back when it closes; after a block is dragged out of a drawer, nothing jumps back
  { ws.clear(); const tb=ws.getToolbox(), it=tb.getToolboxItems()[4], tl=()=>document.querySelector("#bw .blocklyToolboxDiv").getBoundingClientRect().left;
    const b=Blockly.serialization.blocks.append({type:"ev_start",x:0,y:40},ws); Blockly.renderManagement.triggerQueuedRenders(ws); window._klFix();
    tb.setSelectedItem(it); const W=tb.getFlyout().getWidth(); tb.clearSelection(); window._klFix();
    const R=()=>b.getSvgRoot().getBoundingClientRect(), put=x=>ws.scroll(ws.scrollX+(x-R().right),ws.scrollY+($("#bw").getBoundingClientRect().top+120-R().top)), drop=window._klDropped||(()=>{});
    put(tl()-W-120); const a0=R().right; tb.setSelectedItem(it); window._klFix(); const a1=R().right; tb.clearSelection(); window._klFix();
    put(tl()-W/2); const b0=R().right; tb.setSelectedItem(it); window._klFix(); const b1=R().right, edge=tl()-tb.getFlyout().getWidth(); tb.clearSelection(); window._klFix(); const b2=R().right;
    tb.setSelectedItem(it); window._klFix(); const c1=R().right; drop(); tb.clearSelection(); window._klFix(); const c2=R().right;
    ok(Math.abs(a1-a0)<1, `D2 a drawer over empty space moves nothing (${Math.round(a1-a0)} px)`);
    ok(b1<=edge-6 && b1>edge-40 && Math.abs(b2-b0)<2, `D2 a drawer over a block slides it just clear and back (${Math.round(b0)} → ${Math.round(b1)}, edge ${Math.round(edge)} → ${Math.round(b2)})`);
    ok(Math.abs(c2-c1)<1, `D2 after a block is dragged out of a drawer nothing jumps back (${Math.round(c2-c1)} px)`); ws.clear(); }
  // T3 the task cards name the blocks exactly as the blocks read: every highlighted name is the text of a block in the drawers
  { const norm=t=>String(t).replace(/[‎‏?…▾]/g," ").replace(/-?\d+/g," ").replace(/\s+/g," ").trim();
    const phrases=new Set(), words=new Set(), tb=ws.getToolbox(); ws.clear(); for(const v of ["אורך","מטבעות"]) ws.createVariable(v);
    for(const it of tb.getToolboxItems()){ tb.setSelectedItem(it); const fl=tb.getFlyout(); if(!fl) continue;
      for(const b of fl.getWorkspace().getTopBlocks(false)){ const dd=b.inputList.flatMap(i=>i.fieldRow).filter(f=>f instanceof Blockly.FieldDropdown);
        const variants=[[]]; for(const f of dd){ const opts=f.getOptions(false).map(o=>o[1]).filter(o=>!/^(RENAME|DELETE)_/.test(o)); const nv=[]; for(const v of variants) for(const o of opts) nv.push([...v,[f,o]]); variants.splice(0,variants.length,...nv.slice(0,400)); }
        for(const v of variants){ for(const [f,o] of v) f.setValue(o); const t=norm(b.toString()); phrases.add(t); t.split(" ").forEach(w=>words.add(w)); } } }
    tb.clearSelection();
    const extra=new Set(["ציורים","שחקן","אוכל","מכשול","אויב","מטבע",...tb.getToolboxItems().map(i=>i.getName&&i.getName())]);
    for(const tr of ["easy","hard"]) for(const t of KT.build(tr)){ const vars=KF.varNames(t.solution()); const bad=[];
      for(const m of (t.how||"").matchAll(/\*\*([^*]+)\*\*/g)){ const ph=norm(m[1]); if(extra.has(ph)||vars.includes(ph)) continue;
        if([...phrases].some(x=>x.includes(ph))) continue;
        const composite=/[≥≤=<>+]|וגם|או/.test(m[1]) && ph.split(" ").every(w=>words.has(w)||vars.includes(w)||/^[≥≤=<>+]$/.test(w));
        if(!composite) bad.push(m[1]); }
      ok(bad.length===0, `T3 [${tr}] ${t.n} ${t.title}: every block the card names is a real block`+(bad.length?" (not found: "+bad.join(" | ")+")":"")); } }
  // the world file the screen gets: valid for every task's answer, the same world makes the same file, drawings survive the trip
  for(const tr of ["easy","hard"]) for(const t of KT.build(tr)){ const f=KF.buildWorldFile(t.solution(),{},"בדיקה",7), c=KF.checkWorldFile(f);
    ok(c.bad.length===0 && c.bytes<KF.FILEMAX, `F1 [${tr}] ${t.n}: the world file passes the screen's checks (${c.bytes} bytes, ${c.nodes} blocks)`+(c.bad.length?" "+c.bad.join(","):"")); }
  { const p=KT.build("hard").at(-1).solution(), a=KF.buildWorldFile(p,{player:defaultArt("player")},"x",3), b=KF.buildWorldFile(p,{player:defaultArt("player")},"x",3);
    ok(JSON.stringify(a)===JSON.stringify(b), "F2 the same world always makes the same file");
    const art=defaultArt("player"), back=unpackArt(KF.packArt(art)), near=(x,y)=>x===y||(x&&y&&[1,3,5].every(i=>Math.abs(parseInt(x.slice(i,i+2),16)-parseInt(y.slice(i,i+2),16))<=8));
    ok(art.every((c,i)=>near(c,back[i])), "F3 a drawing comes back from the screen as it went (the screen's colors are 16-bit)");
    ok(a.img.text.length===1 && a.img.title.w>8 && f3vars(a), "F4 the file carries the title and each text as pictures, and its variables by number"); }
  ok($("#scrTxt").textContent==="חבר את המסך", "L1 with no screen, the chip offers to connect it");
  // P1 every guess is true: on the world before the task, what really happens is the answer it calls right
  for(const tr of ["easy","hard"]){ const T=KT.build(tr); T.forEach((t,i)=>{ if(!t.predict) return; const prev=i?T[i-1].solution():{handlers:[]}, W=E.newWorld(100), st=KT.newStats(i?T[i-1].art:[]);
      for(let k=0;k<120&&!W.over&&!W.won;k++){ const b=KT.snap(W); KT.addStats(st,W,E.step(W,prev,KT.bot(W,k)),b); }
      ok(t.predict.check(st)===t.predict.right, `P1 [${tr}] ${t.n} ${t.title}: the guess's right answer is what happens (${t.predict.check(st)})`); }); }
  // the page: guide, track, controls
  setTrack("easy"); goTask(0); ok($("#guide .gt").textContent===KT.build("easy")[0].title && $("#guide .how b"), "G1 the guide shows the task with its blocks marked");
  $("#nextBtn").click(); ok(cur===1, "G2 'הבא' opens the next task"); $("#prevBtn").click(); ok(cur===0, "G2 the back arrow returns");
  $("#bitiBtn").click(); ok($("#hint").classList.contains("show"), "G3 Biti shows help");
  setTrack("hard"); ok(TASKS.length===10 && !$("#guide .how b"), "G4 the advanced track has 10 tasks and states only the task");
  setTrack("easy");
  loadWorld(KT.build("easy")[4].solution()); compile();
  goTask(4); restart(false); for(let i=0;i<900&&!DONE.has(5);i++){ inputQ=[KT.bot(S,i)].filter(Boolean); tick(); if(S.over||S.won) restart(false); }
  ok(DONE.has(5) && $("#goals .goal.ok"), "G5 playing the world on the screen ticks the task's goal");
  ok(!!$("#sScore").textContent.match(/\d/), "S1 the screen shows the score");
  ok($("#mem").textContent.includes("נקודות") && $("#tcount").textContent.includes("/"), "U1 game memory and the target's count show under the screen");
  ok(!$("#tdone").hidden && $("#tnext"), "U2 a finished task shows 'המשימה הושלמה!' with a big next button");
  showCode(true); ok(!$("#codep").hidden && /game\.onStart|sprites\.onOverlap/.test($("#codev").textContent), "K1 the code button opens a panel with the world as code"); showCode(false); ok($("#codep").hidden, "K1 and closes it");
  { const S0=S; S=E.newWorld(1); prog={handlers:[{id:"x",ev:"start",body:[{op:"create",kind:"player",x:{op:"num",v:3},y:{op:"num",v:3}},{op:"create",kind:"food",x:{op:"num",v:3},y:{op:"num",v:3}}]}]}; said=new Set(); const ev=E.step(S,prog,null); nudge(ev);
    ok($("#say").textContent.includes("אוכל"), "N1 Biti notices a missing block (the player touched food and nothing happened)"); S=S0; }
  // O1-O2 blocks never lie on top of each other: a block dropped loose on a stack slides to a free place; a stack that grew over its neighbour pushes the neighbour aside
  { ws.clear(); const ap=j=>Blockly.serialization.blocks.append(j,ws), rq=()=>Blockly.renderManagement.triggerQueuedRenders(ws), C=Blockly.utils.Coordinate;
    const overlaps=()=>{ rq(); const R=ws.getTopBlocks(false).map(b=>b.getBoundingRectangle()); let h=0; for(let i=0;i<R.length;i++) for(let j=i+1;j<R.length;j++){ const a=R[i],b=R[j]; if(a.left<b.right&&b.left<a.right&&a.top<b.bottom&&b.top<a.bottom) h++; } return h; };
    const st=typeof settle==="function"?settle:()=>{};
    const A=ap({type:"ev_start",x:0,y:0,inputs:{DO:{block:{type:"spr_create_rand",next:{block:{type:"spr_dir"}}}}}}); rq(); const a0=A.getRelativeToSurfaceXY();
    const L=ap({type:"info_lives"}); L.moveTo(new C(a0.x-40,a0.y+22)); const o1=overlaps(); st(L);
    ok(o1===1 && overlaps()===0, `O1 a block dropped loose on a stack slides off it (${o1} → ${overlaps()} overlaps)`);
    L.dispose(); rq(); const B=ap({type:"ev_step"}); B.moveTo(new C(a0.x, A.getBoundingRectangle().bottom+6)); rq(); const g=ap({type:"spr_forward"});
    A.getInputTargetBlock("DO").getNextBlock().nextConnection.connect(g.previousConnection); const o2=overlaps(); st(g); const a1=A.getRelativeToSurfaceXY();
    ok(o2===1 && overlaps()===0 && a1.x===a0.x && a1.y===a0.y, `O2 a stack that grows over its neighbour pushes the neighbour aside, and stays put (${o2} → ${overlaps()} overlaps)`);
    ws.clear(); }
  // TR1 the whole trash a kid sees while dragging deletes: its delete area covers the open trash, words included
  { const tr=$("#trash"); tr.style.transition="none"; tr.classList.add("drag"); const r=tr.getBoundingClientRect(); ws.recordDragTargets(); const pts=[[r.left+8,r.top+r.height/2],[r.left+r.width/2,r.top+r.height/2],[r.right-8,r.top+r.height/2]];
    const got=pts.map(([x,y])=>ws.getDragTarget({clientX:x,clientY:y})===ws.trashcan); tr.classList.remove("drag"); tr.style.transition="";
    ok(r.width>150 && got.every(Boolean), `TR1 dropping anywhere on the open trash deletes (${got.join(",")})`); }
  // M1-M2 "אם" and "חבר" grow and shrink with + / − on the block (no gear window): + adds אחרת, then אחרת אם; − takes the last off; blocks inside stay
  { ws.clear(); const ap=j=>Blockly.serialization.blocks.append(j,ws), F=(b,n)=>b.getField(n), click=f=>f&&f.clickHandler&&f.clickHandler(f);
    const b=ap({type:"controls_if",inputs:{DO0:{block:{type:"game_win"}}}}); const gear=b.getIcons?b.getIcons().some(i=>i.getType&&String(i.getType())==="mutator"):true;
    click(F(b,"KLP")); const s1=!!b.getInput("ELSE"); b.getInput("ELSE")&&b.getInput("ELSE").connection.connect(ap({type:"game_over"}).previousConnection);
    click(F(b,"KLP")); const s2=!!b.getInput("IF1")&&b.getInputTargetBlock("ELSE")&&b.getInputTargetBlock("ELSE").type==="game_over";
    const rows=b.inputList.map(i=>i.name).join(","), head=!!b.getInput("THEN0")&&!!b.getInput("THEN1")&&b.getInputsInline()&&!b.getInput("DO0").fieldRow.some(f=>f.getText&&f.getText().trim());
    const own=!!F(b,"KLM1")&&!!F(b,"KLME")&&!F(b,"KLM");
    click(F(b,"KLM1")); const s3=!b.getInput("IF1")&&!!b.getInput("ELSE")&&b.getInputTargetBlock("ELSE")&&b.getInputTargetBlock("DO0").type==="game_win";
    click(F(b,"KLME")); const s4=!b.getInput("ELSE")&&!F(b,"KLME");
    ok(!gear && s1 && s2 && s3 && s4, `M1 "אם" has + / − instead of a gear window (gear:${gear}, +:${s1}, +:${s2}, −:${s3}, −:${s4})`);
    ok(head && own, `M3 each case of "אם" is one header row (condition, then אז) and every added row has its own − (${rows})`);
    const j=ap({type:"text_join"}); click(F(j,"KLP")); const t3=!!j.getInput("ADD2"); click(F(j,"KLM")); const t2=!j.getInput("ADD2")&&!!j.getInput("ADD1");
    ok(t3 && t2 && !F(j,"KLM"), `M2 "חבר" adds a slot with + and removes it with −, never fewer than two (${t3},${t2})`); ws.clear(); }
  // Q1 the ⋯ button of a block sits on that block's own top corner, even when a wider block follows it in the stack
  { ws.clear(); const ap=j=>Blockly.serialization.blocks.append(j,ws);
    const N=v=>({shadow:{type:"math_number",fields:{NUM:v}}}), XB={block:{type:"math_arithmetic",inputs:{A:N(1),B:N(1)}}}, SC={type:"spr_create",inputs:{X:XB,Y:N(5)}};
    const A=ap({type:"ev_start",x:0,y:0,inputs:{DO:{block:{type:"spr_create_rand",next:{block:SC}}}}}); Blockly.renderManagement.triggerQueuedRenders(ws);
    const b=A.getInputTargetBlock("DO"); b.pathObject.svgPath.dispatchEvent(new MouseEvent("mouseover",{bubbles:true}));
    const m=$(".bmenu").getBoundingClientRect(), r=b.pathObject.svgPath.getBoundingClientRect(), cx=m.left+m.width/2, cy=m.top+m.height/2;
    ok(Math.abs(cx-r.left)<14 && Math.abs(cy-r.top)<14, `Q1 a block's ⋯ sits on its own corner (${Math.round(cx-r.left)}, ${Math.round(cy-r.top)} px off)`); $(".bmenu").classList.remove("show"); ws.clear(); }
  // H1 tab shapes tell the types apart: two blocks show the same tab only if they really connect (numbers round, true/false pointed, text square)
  { const tb=ws.getToolbox(), cs=ws.getRenderer().getConstants(), ck=ws.connectionChecker, outs=[], ins=[];
    for(const it of tb.getToolboxItems()){ tb.setSelectedItem(it); const fl=tb.getFlyout(); if(!fl) continue;
      for(const b of fl.getWorkspace().getAllBlocks(false)){ if(b.outputConnection&&b.outputConnection.getCheck()) outs.push([b.type,b.outputConnection]);
        for(const inp of b.inputList) if(inp.connection&&inp.connection.type===Blockly.ConnectionType.INPUT_VALUE&&inp.connection.getCheck()) ins.push([b.type+"."+inp.name,inp.connection]); } }
    tb.clearSelection(); const bad=[];
    for(const [on,o] of outs) for(const [iname,i] of ins){ const fits=ck.doTypeChecks(o,i), same=cs.shapeFor(o)===cs.shapeFor(i); if(fits!==same) bad.push(`${on}→${iname}`); }
    ok(outs.length>5 && ins.length>5 && !bad.length, `H1 a value block's tab matches a slot's only when it fits (${bad.length} mismatches${bad.length?": "+[...new Set(bad)].slice(0,4).join(", "):""})`); }
  // M4 each added case of "אם" is its own darker band with a divider, in clear words: "אחרת, אם … אז" and "בכל מקרה אחר"
  { ws.clear(); const b=Blockly.serialization.blocks.append({type:"controls_if",extraState:{elseIfCount:1,hasElse:true}},ws); Blockly.renderManagement.triggerQueuedRenders(ws);
    const band=b.getSvgRoot().querySelector(":scope > path.klBand"), n=band?(band.getAttribute("d").match(/M/g)||[]).length:0, txt=b.toString();
    ok(n===2 && /אחרת, אם/.test(txt) && /בכל מקרה אחר/.test(txt), `M4 each added case of "אם" is its own band with clear words (${n} bands; ${txt})`); ws.clear(); }
  // X1 a chosen block shows its name and options in the bar; שכפל makes a copy in a free place, מחק removes it, and the bar goes
  { loadWorld(KT.build("easy")[4].solution()); const b=ws.getTopBlocks(true)[0].getInputTargetBlock("DO"); Blockly.common.setSelected(b); selShow(); const shown=!$("#selbar").hidden&&$("#selName").textContent.includes("רקע");
    const n0=ws.getAllBlocks(false).length; $("#selDup").click(); const n1=ws.getAllBlocks(false).length; Blockly.renderManagement.triggerQueuedRenders(ws);
    const R=ws.getTopBlocks(false).map(x=>x.getBoundingRectangle()); let h=0; for(let i=0;i<R.length;i++) for(let j=i+1;j<R.length;j++){ const p=R[i],q=R[j]; if(p.left<q.right&&q.left<p.right&&p.top<q.bottom&&q.top<p.bottom) h++; }
    $("#selDel").click(); const n2=ws.getAllBlocks(false).length; Blockly.common.setSelected(null); selShow();
    ok(shown && n1>n0 && h===0 && n2<n1 && $("#selbar").hidden, `X1 a chosen block's options show in the bar: duplicate (${n0}→${n1}, ${h} overlaps), delete (→${n2}), then the bar hides`); ws.clear(); }
  // V1-V3 the variables drawer says what a box is, offers a big button on the right side, then the three things a box can do
  { ws.clear(); lastVar=null; const tb=ws.getToolbox(), it=tb.getToolboxItems().find(i=>i.getName&&i.getName()==="משתנים"); tb.setSelectedItem(it); const fl=tb.getFlyout();
    const btn=(fl.buttons_||[]).find(b=>!b.isLabel()), W=fl.getWidth()/fl.getWorkspace().scale, labels=(fl.buttons_||[]).filter(b=>b.isLabel()).map(b=>b.getButtonText()).join(" ");
    ok(btn && /משתנה חדש/.test(btn.getButtonText()) && btn.getPosition().x+btn.width>W-fl.MARGIN-fl.tabWidth_-2 && /קופסה/.test(labels) && /עוד אין משתנים/.test(labels) && fl.getWorkspace().getTopBlocks(false).length===0,
      "V1 an empty variables drawer explains a box, and its new-variable button sits on the right");
    newVar(); $("#vname").value=""; $("#vform").requestSubmit(); const e1=$("#verr").textContent; $("#vname").value="נקודות"; $("#vform").requestSubmit(); const e2=$("#verr").textContent;
    $("#vsug button").click(); $("#vform").requestSubmit();
    const types=fl.getWorkspace().getTopBlocks(false).map(b=>b.type).join(","), lab2=(fl.buttons_||[]).filter(b=>b.isLabel()).map(b=>b.getButtonText()).join(" ");
    ok(e1&&e2&&$("#vdlg").hidden&&ws.getAllVariables().length===1&&types==="variables_set,math_change,variables_get"&&/שים מספר/.test(lab2)&&/הוסף/.test(lab2), `V2 naming a box refuses an empty or taken name, then the drawer offers set / change / get for it (${types})`);
    ok($("#mem .v") && $("#mem .v").textContent.includes("אורך") && $("#mem .v b").textContent==="0", "V3 a new box shows under the screen at once, with 0");
    ok(tb.getSelectedItem()===it && fl.isVisible(), "V4 after naming a box the variables drawer stays open, with the new box in it");
    tb.clearSelection(); ws.clear(); }
  stop();
  const pre=document.createElement("pre"); pre.id="qaOut"; pre.textContent=`QA ${fail.length?"FAIL":"PASS"} — ${out.length-fail.length}/${out.length} checks passed\n\n`+out.join("\n"); document.body.appendChild(pre);
}
if(QA) setTimeout(()=>{ try{ selftest(); }catch(e){ const pre=document.createElement("pre"); pre.id="qaOut"; pre.textContent="QA CRASH "+e.stack; document.body.appendChild(pre); } },300);
})();
