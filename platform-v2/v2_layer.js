
/* =====================================================================
   KIDS LAB 2.0 · Snake as one long game built across lessons, with step-by-step instructions (each step: what to build,
   the blocks it takes, the goal). Every block is in the panel from the start. Two tracks: רגיל (level-1 concepts) and
   מתקדם (adds level-2 steps). Each step names the concepts and levels it teaches, from the Concepts sheet of the backlog
   (level 1 = what every kid can do, level 2 = the advanced kid). The game screen floats over the page.
   ===================================================================== */
const V1S=SNAKE_LEVELS.slice();   // the 1.0 missions, reused as the base of the steps
let TRACK=(typeof location!=="undefined" && new URLSearchParams(location.search).get("track")==="hard") ? "hard" : "easy";
let OBS_N=6;
SNAKE_T.length_at.ns=[4,5,8,10];
// 2.0: the snake is steered by swiping (on the screen and on the board), so the event is "מחליקים"
for(const d of ["up","down","left","right"]){ const t=SNAKE_T["press_"+d]; t.he=t.he.replace("לוחצים","מחליקים"); t.code=`swiped == "${d}"`; }
SNAKE_PH.find(p=>p.id==="press").he="כשמחליקים";   // 2.0: a short length, so a kid reaches it before winning at 5 points                       // the step that teaches obstacles (their look before / in / after it)
const ALL_WHEN=Object.keys(SNAKE_T).filter(k=>!SNAKE_T[k].learned), ALL_DO=Object.keys(SNAKE_A);
function buildSnakeSteps(track){
  const H=track==="hard", steps=[], sol={};
  // each spec: lesson, base mission (1.0), title, how (the instruction), change (from the last step's rules), and overrides
  const S=[
    {ls:0, base:1, title:"המשחק שלי", learn:[["פירוק בעיה",1]], how:"תן שם למשחק, ובחר זירה, צבע לנחש ואוכל. רואים הכול מיד על המסך.", change:r=>r},
    {ls:1, base:3, title:"תנועה", learn:[["אירועים",1],["קואורדינטות",1]], how:"ב״כשמחליקים״ בנה ארבעה כללים: ״מחליקים ↑״ עם ״פנה ↑״, וכך גם ↓, ← ו־→. ואז הרץ והחלק על הלוח.",
      change:r=>[...r,R("press_up","turn_up"),R("press_down","turn_down"),R("press_left","turn_left"),R("press_right","turn_right")],
      goals:[{t:"הנחש פונה למעלה",press:"up",test:ST=>ST.dirs.has("up")},{t:"הנחש זז לכל הכיוונים",test:ST=>ST.dirs.size===4}],
      intro:"הנחש זז רק ימינה. בנה כללים: כשמחליקים לכיוון, הנחש פונה אליו.", hint:"לכל כיוון כלל: ״מחליקים ↑״ עם ״פנה ↑״. ארבעה כללים, ארבעה כיוונים.",
      concept:"אירוע הוא משהו שקורה, כמו החלקה. כלל אומר: כאשר האירוע קורה, אז עושים פעולה.", win:"הנחש שלך זז לכל כיוון! בנית ארבעה כללים של אירועים.", predict:null, nudges:[]},
    {ls:2, base:4, title:"אוכלים", learn:[["התנגשויות",1]], how:"גרור ״הראש נוגע באוכל״ אל ״כשנוגעים״, ולתוכו ״אוכל חדש״. עכשיו תאכל!", change:r=>[...r,R("touch_food","food_new")],
      goals:[{t:"האוכל קופץ למקום חדש",test:ST=>ST.foodMoved>=1}], intro:"הנחש עובר דרך האוכל. בנה כלל: כשהראש נוגע באוכל, מופיע אוכל חדש.", predict:null, nudges:[],
      hint:"״הראש נוגע באוכל״ אל ״כשנוגעים״, ולתוכו ״אוכל חדש״.", concept:"התנגשות: בכל צעד המשחק בודק אם הראש נמצא על האוכל. זה אירוע.", win:"האוכל קופץ! בנית אירוע של נגיעה."},
    {ls:2, base:4, title:"נקודות", learn:[["משתנים",1]], how:"הוסף ״נקודות ‎+1״ לתוך הכלל של האוכל. תסתכל על ״נקודות״ בזיכרון המשחק.", change:r=>r.map(x=>x.when==="touch_food"?{...x,do:[...x.do,"score_add"]}:x),
      goals:[{t:"קיבלת נקודה",test:ST=>ST.maxScore>=1},{t:"3 נקודות",test:ST=>ST.maxScore>=3}], intro:"אוכלים, אבל אין ניקוד. הוסף נקודה על כל אוכל.", predict:null, nudges:[],
      hint:"גרור ״נקודות +1״ לתוך הכלל של האוכל, ליד ״אוכל חדש״.", concept:"משתנה הוא קופסה עם שם שזוכרת מספר. ״נקודות +1״ מוסיף לה אחד.", win:"יש ניקוד! המשתנה ״נקודות״ זוכר כל אכילה."},
    {ls:2, base:4, title:"ניצחון", learn:[["תנאים",1],["השוואה",1]], how:"גרור ״נקודות מגיעות ל-״ אל ״בדיקות״, בחר 5, ולתוכו ״ניצחון״.", change:r=>[...r,Rn("score_at",5,"win")],
      goals:[{t:"ניצחון ב-5 נקודות",test:ST=>ST.winAt===5}], intro:"אפשר לאכול לנצח. בנה תנאי: כשהנקודות מגיעות ל-5, ניצחת.", predict:null},
    ...(H?[{ls:2, base:4, title:"רמות מהירות", learn:[["מצבי משחק ורמות",2],["תנאים",2]], hard:true, how:"עוד כלל ב״בדיקות״: ״נקודות מגיעות ל-״ 3 עם ״מהירות ‎+1״. שני כללים בודקים את אותו משתנה.",
      change:r=>[...r,Rn("score_at",3,"speed_up")], goals:[{t:"המהירות עלתה ב-3 נקודות",test:ST=>ST.speedAt[0]===3},{t:"ניצחון ב-5 נקודות",test:ST=>ST.winAt===5}],
      intro:"משחק טוב נהיה קשה יותר. תן לנחש להאיץ כשהוא מגיע ל-3 נקודות.", hint:"״נקודות מגיעות ל-״ עם 3, ולתוכו ״מהירות +1״. הכלל של 5 נשאר לניצחון.",
      concept:"רמות: אותו משתנה, נקודות, מפעיל כמה כללים בזמנים שונים. כך בונים שלבים במשחק.", win:"יש רמות! המשחק מאיץ באמצע ומסתיים בניצחון.", predict:null}]:[]),
    {ls:3, base:5, title:"גדלים", learn:[["רשימות",1]], how:"הוסף ״הגוף גדל ב-1״ לכלל של האוכל. תסתכל על ״אורך״ בזיכרון המשחק.", change:r=>r.map(x=>x.when==="touch_food"?{...x,do:[...x.do,"grow"]}:x),
      goals:[{t:"הנחש גדל כשהוא אוכל",test:ST=>ST.grewOnEat>=1}], intro:"הנחש נשאר קטן. הגוף שלו הוא רשימה: בנה כלל שמוסיף לה חלק בכל אכילה.", tests:[], predict:null},
    ...(H?[{ls:3, base:5, title:"אורך מנצח", learn:[["תנאים",2],["רשימות",1]], hard:true, how:"ב״בדיקות״: ״אורך מגיע ל-״ 4, ולתוכו ״הודעה״. כתוב בה מה שתרצה.",
      change:r=>[...r,Rn("length_at",4,"message")], goals:[{t:"הודעה כשהנחש באורך 4",test:ST=>(ST.msgAt||[]).includes(4)}],
      intro:"גם לאורך יש משתנה. תן לנחש לשלוח הודעה כשהגוף מגיע ל-4.", hint:"״אורך מגיע ל-״ עם 4, ולתוכו ״הודעה״. אחר כך שחק עד שהנחש ארוך.",
      concept:"הגוף הוא רשימה, ו״אורך״ סופר כמה חלקים יש בה. אפשר לבדוק אותו כמו כל משתנה.", win:"הרשימה גדלה, והמשחק שם לב! בדקת את האורך שלה.", predict:null, msg:"איזה נחש ארוך!", tests:[]}]:[]),
    {ls:3, base:5, title:"זהירות, גוף!", learn:[["התנגשויות",1],["בדיקה ודיבאג",1]], how:"גרור ״הראש נוגע בגוף״ אל ״כשנוגעים״, ולתוכו ״סוף המשחק״. ואז ״▶ בדוק״.", change:r=>[...r,R("touch_body","game_over")],
      goals:[{t:"בדקת: נגיעה בגוף מסיימת",testId:"body",test:ST=>!!ST.tested.body}], intro:"הנחש עובר דרך עצמו. בנה כלל: נגיעה בגוף מסיימת את המשחק.", predict:null},
    {ls:3, base:6, title:"מכשולים", learn:[["התנגשויות",1],["בדיקה ודיבאג",2]], how:"גרור ״הראש נוגע במכשול״ אל ״כשנוגעים״, ובחר מה קורה: ״סוף המשחק״ או ״נקודות ‎-1״.", change:r=>[...r,R("touch_obstacle","game_over")], obs:true},
    ...(H?[
      {ls:4, base:7, title:"הנחש מקבל מוח", learn:[["אלגוריתמים",2]], hard:true, how:"ב״המוח של הנחש״ בנה ארבעה כללים: ״האוכל למעלה״ עם ״פנה ↑״, וכך גם למטה, ימינה ושמאלה.", change:r=>[...r,...BRAIN4()],
        goals:[{t:"הנחש אוכל לבד",test:ST=>ST.autoEaten>=1},{t:"הנחש אכל לבד 2 פעמים",test:ST=>ST.autoEaten>=2}]},
      {ls:4, base:8, title:"נחש זהיר", learn:[["סדר",2],["אלגוריתמים",2]], hard:true, last:true, how:"״יש סכנה לפניי״ עם ״פנה לכיוון בטוח״, בראש המוח. שנה את הניצחון ל-15, ואז ״שלח למסך״.",
        change:r=>[...r.map(x=>x.when==="score_at"&&x.do.includes("win")?{...x,n:15}:x),R("danger_ahead","turn_safe")]}
    ]:[
      {ls:4, base:8, title:"המשחק שלי מוכן", learn:[["פרמטרים",1],["בדיקה ודיבאג",1]], last:true, how:"שנה את הניצחון ל-10 נקודות: לחץ על המספר בכלל. שחק עד ניצחון, ואז ״שלח למסך״.",
        change:r=>r.map(x=>x.when==="score_at"&&x.do.includes("win")?{...x,n:10}:x), mode:"manual",
        goals:[{t:"ניצחון ב-10 נקודות",test:ST=>ST.winAt===10},{t:"שלחת את המשחק למסך",send:true,test:ST=>(ST.sent||0)>=1}],
        intro:"המשחק כמעט מוכן. עשה אותו קשה יותר, נצח, ושלח אותו למסך.", hint:"לחץ על המספר בכלל ״נקודות מגיעות ל-״ עד שיופיע 10. אחר כך שחק ונצח.", nudges:[],
        concept:"מספר בכלל הוא פרמטר: משנים אותו, וכל המשחק משתנה בלי לבנות כלל חדש.", win:"המשחק שלך מוכן ועל המסך! עכשיו חבר יכול לשחק.", predict:null, teachesOrder:false, focus:null, qa:{runs:[{policy:"careful",steps:900}],send:true}}
    ])
  ];
  let rules=[];
  S.forEach((s,i)=>{ const n=i+1, base=V1S[s.base-1]; rules=s.change(rules.map(r=>({...r,do:[...r.do]}))); const mine=rules.map(r=>({...r,do:[...r.do]}));
    sol[n]=()=>mine.map(r=>({...r,do:[...r.do]}));
    const st={...base, ...s, n, st:s.ls, palette: base.mode==="design" ? {when:[],do:[]} : {when:ALL_WHEN.slice(), do:ALL_DO.slice()}};
    delete st.ls; delete st.change; delete st.base;
    if(s.obs) OBS_N=n;
    st.solution=sol[n]; st.starter=()=>(n>1?sol[n-1]():[]);
    if(st.alts && !s.obs) delete st.alts;
    if(s.tests&&!s.tests.length) delete st.tests;
    if(st.mode!=="design" && !st.qa.runs.some(r=>r.policy)) st.qa={runs:[{policy:"careful",steps:600}]};
    steps.push(st); });
  // the body test belongs to the step that teaches it
  const body=steps.find(x=>x.title==="זהירות, גוף!"); body.tests=V1S[4].tests; body.qa={runs:[{policy:"careful",steps:400}]};
  const grow=steps.find(x=>x.title==="גדלים"); delete grow.tests; for(const x of steps) if(x.title==="אורך מנצח") delete x.tests; grow.qa={runs:[{policy:"careful",steps:600}]};
  // the steps that move the brain rely on 1.0's missions; the "speed" and "length" steps need a careful player for long enough
  for(const s of steps) if(s.title==="רמות מהירות"||s.title==="אורך מנצח") s.qa={runs:[{policy:"careful",steps:1500}]};
  return {steps, sol, stages:[{name:"עיצוב",col:"#0b7a7a"},{name:"תנועה",col:"#b05a00"},{name:"אוכל ונקודות",col:"#1666b0"},{name:"גוף ומכשולים",col:"#b4245b"},{name:H?"מוח לנחש":"המשחק מוכן",col:"#5b3fd6"}]};
}
function applyTrack(t){
  TRACK=t; const b=buildSnakeSteps(t), P0=PROJECTS.snake;
  P0.LEVELS=b.steps; P0.SOL=b.sol; P0.STAGES=b.stages; P0.sess=null;
  P0.journey=()=>[["brush","שם, זירה, צבע"],["press-up","החלקה ותנועה"],["touch-food","אוכל, נקודות, ניצחון"],["touch-body","גוף ומכשולים"],[t==="hard"?"food-dir-right":"win",t==="hard"?"מוח שמשחק לבד":"המשחק מוכן ונשלח"]];
  P0.memFrom= t==="hard" ? {"x":2,"y":2,"נקודות":4,"מהירות":6,"אורך":7} : {"x":2,"y":2,"נקודות":4,"אורך":6,"מהירות":6};
  if(P && P.key==="snake"){ LEVELS=P0.LEVELS; SOL=P0.SOL; STAGES=P0.STAGES; resetSession(); }
}
// 2.0 stats: the length when a message showed, and wins of a snake that plays by itself
{ const add=snakeAddStats; PROJECTS.snake.addStats=(ST,S,ev,mode)=>{ add(ST,S,ev,mode); if(ev.msg) ST.msgAt=[...(ST.msgAt||[]),S.snake.length+S.grow]; if(ev.win&&mode==="auto") ST.autoWins=(ST.autoWins||0)+1; };
  const cst=PROJECTS.snake.cloneST; PROJECTS.snake.cloneST=st=>({...cst(st), msgAt:[...(st.msgAt||[])]}); }
applyTrack(TRACK);

/* ---------- the instruction card (inside the goal card): step dots, "step X of N", the title, what to do, the blocks it takes */
const blockByName={}; for(const [k,d] of [...Object.entries(SNAKE_T),...Object.entries(SNAKE_A)]) blockByName[d.he.replace(/[‎‏]/g,"").trim()]=d;
function tutHTML(s){ return esc(s).replace(/״([^״]+)״/g,(m,nm)=>{ const k=nm.replace(/[‎‏]/g,"").replace(/\s*\d+$/,"").trim(), d=blockByName[k]||blockByName[k+"-"]||blockByName[k.replace(/-$/,"")];
  return d?`<span class="tchip" style="--c:${CAT[d.cat]}">${glyph(d.icon,"width:13px;height:13px")}${esc(nm)}</span>`:`<b>${esc(nm)}</b>`; }); }
function tutExample(lv){
  const key=r=>r.when+">"+r.do.join(","), before=new Set(lv.starter().map(key)), add=lv.solution().filter(r=>!before.has(key(r)));
  if(!add.length) return "";
  return `<div class="texample">${add.map(r=>`<div class="trow2"><span class="tw">כאשר</span>${tileR(T[r.when],T[r.when].he+(r.n!=null&&T[r.when].ns?r.n:""))}</span><span class="tar">←</span>${r.do.map(a=>tileR(A[a],A[a].he)+"</span>").join("")}</div>`).join("")}</div>`;
}
function renderTut(){
  if(P.key!=="snake"){ $("#tut").hidden=true; return; }
  const lv=LV, N=LEVELS.length;
  $("#tut").hidden=false;
  $("#tut").innerHTML=`<div class="tnav"><button type="button" class="tbtn" id="tPrev" ${lv.n<=1?"disabled":""} aria-label="השלב הקודם"><svg viewBox="0 0 24 24" width="18" height="18" fill="none" stroke="currentColor" stroke-width="3" stroke-linecap="round" stroke-linejoin="round"><path d="M9 6l6 6-6 6"/></svg></button>
    <div class="tdots">${LEVELS.map(l=>`<button type="button" class="tdot ${l===lv?"now":""} ${DONE.has(l.n)?"done":""}" data-tstep="${l.n}" title="${esc(l.title)}">${l===lv?l.n:""}</button>`).join("")}</div>
    <button type="button" class="tbtn" id="tNext" ${lv.n>=N?"disabled":""} aria-label="השלב הבא"><svg viewBox="0 0 24 24" width="18" height="18" fill="none" stroke="currentColor" stroke-width="3" stroke-linecap="round" stroke-linejoin="round"><path d="M15 6l-6 6 6 6"/></svg></button></div>
    <div class="tmeta">${esc(STAGES[lv.st].name)} · שלב ${lv.n} מתוך ${N}${lv.hard?' · <span class="thard">מתקדם</span>':""}</div>
    <h3 class="ttitle">${esc(lv.title)}</h3>${lv.learn?`<div class="tlearn">לומדים: ${lv.learn.map(([c,l])=>`<span class="tlv l${l}">${esc(c)} · רמה ${l}</span>`).join("")}</div>`:""}<p class="thow">${tutHTML(lv.how||lv.intro)}</p>${lv.mode==="design"?"":tutExample(lv)}`;
  $("#tPrev").onclick=()=>openLevel(LEVELS[lv.n-2]); $("#tNext").onclick=()=>openLevel(LEVELS[lv.n],false,"next");
  $("#tut").querySelectorAll("[data-tstep]").forEach(b=>b.onclick=()=>openLevel(LEVELS[+b.dataset.tstep-1]));
  $("#tut").classList.toggle("alldone", DONE.has(lv.n));
}
{ const g=$("#goal"); const t=document.createElement("div"); t.id="tut"; t.className="tut"; g.parentNode.insertBefore(t,g); }
const _openLevel=openLevel; openLevel=function(lv,fresh,quiet){ const r=_openLevel(lv,fresh,quiet); renderTut(); return r; };
const _renderGoals=renderGoals; renderGoals=function(){ const had=DONE.has(LV.n); const r=_renderGoals(); if(!had && DONE.has(LV.n)){ renderTut();
  /* the platform talks to the screen at every step: a finished step goes to the screen by itself, when one is connected */
  if(!QA && P.key==="snake" && SER.port && LV.mode!=="design") setTimeout(()=>{ if(!sending) sendGame(false); }, 1400); } return r; };

/* ---------- the track: on the landing (רגיל / מתקדם) */
{ const go=$("#homeGo"); const box=document.createElement("div"); box.className="tracks"; box.id="tracks";
  box.innerHTML=`<span class="tl">המסלול:</span><button type="button" class="trk" data-track="easy">רגיל</button><button type="button" class="trk" data-track="hard">מתקדם</button>`;
  go.parentNode.insertBefore(box,go);
  box.addEventListener("click",e=>{ const b=e.target.closest("[data-track]"); if(!b||b.dataset.track===TRACK) return; applyTrack(b.dataset.track); LV=LEVELS[0]; showHome(false); }); }
const _showHome=showHome; showHome=function(p){ const r=_showHome(p); const t=$("#tracks"); t.hidden=P.key!=="snake"; t.querySelectorAll("[data-track]").forEach(b=>b.setAttribute("aria-pressed",b.dataset.track===TRACK)); return r; };

/* ---------- the game screen floats over the page, like a handheld: drag it by its top, fold it small */
{ const shell=document.querySelector("main.shell"), card=document.querySelector("main.shell > aside > section.card"), left=card.parentNode, right=$("#goal").closest("aside"), build=shell.querySelector("section.build");
  card.classList.add("floatgame"); document.body.appendChild(card);
  const bar=document.createElement("div"); bar.className="fbar"; bar.innerHTML=`<span class="fgrip" aria-hidden="true">⋮⋮</span><b>המשחק שלי</b><button type="button" class="fmin" id="fMin" aria-label="הקטן">–</button>`; card.prepend(bar);
  $("#fMin").onclick=()=>{ card.classList.toggle("folded"); $("#fMin").textContent=card.classList.contains("folded")?"+":"–"; };
  let drag=null; bar.addEventListener("pointerdown",e=>{ if(e.target.closest("button")) return; const r=card.getBoundingClientRect(); drag={dx:e.clientX-r.left, dy:e.clientY-r.top}; bar.setPointerCapture(e.pointerId); });
  bar.addEventListener("pointermove",e=>{ if(!drag) return; const x=Math.max(0,Math.min(innerWidth-120,e.clientX-drag.dx)), y=Math.max(0,Math.min(innerHeight-40,e.clientY-drag.dy)); Object.assign(card.style,{left:x+"px",top:y+"px",right:"auto",bottom:"auto"}); });
  bar.addEventListener("pointerup",()=>{ drag=null; });
  const guide=document.createElement("aside"); guide.className="v2sec v2guide"; guide.append($("#goal"), $("#tut"), $("#bubble"));
  const acts=document.createElement("aside"); acts.className="v2sec v2acts"; acts.append($("#toolbox"));
  build.classList.add("v2sec","v2build"); left.remove(); right.remove(); shell.append(guide, acts, build); shell.classList.add("v2shell");
  // the slim top bar: name, the step's place, progress, the games and the buttons that were on the rail
  const top=document.createElement("header"); top.className="v2top";
  top.innerHTML=`<span class="v2logo">${document.querySelector(".rlogo").innerHTML}</span><b class="v2name">סדנת הבונים</b><span class="v2where" id="v2where"></span>
    <span class="v2prog" title="שלבים שהושלמו"><span class="v2tube"><i id="v2fill"></i></span><span dir="ltr" id="v2n">0/0</span></span><span class="v2sp"></span>`;
  top.append(document.querySelector("#rail .rbtns")); document.body.prepend(top); $("#rail").classList.add("v2hidden"); }
const _renderRail=renderRail; renderRail=function(){ const r=_renderRail(); const N=LEVELS.length; if($("#v2n")){ $("#v2n").textContent=`${DONE.size}/${N}`; $("#v2fill").style.width=(DONE.size/N*100)+"%";
  $("#v2where").textContent = LV ? `${P.he} · ${STAGES[LV.st].name}${P.key==="snake"?" · "+(TRACK==="hard"?"מסלול מתקדם":"מסלול רגיל"):""}` : ""; } return r; };
document.title="סדנת הבונים 2.0";
{ const rc=PROJECTS.snake.renderControls; PROJECTS.snake.renderControls=()=>{ rc(); $("#ctlTxt").textContent="שולטים בנחש בהחלקה על הלוח, או בחצים במקלדת"; }; }
