/* Kids Lab 2.0 · "עולם משלי": one world the kid builds across lessons, task by task.
   רגיל (level-1 concepts): the task card says how, with the blocks to use. מתקדם: only the task, level-2 concepts, two more tasks.
   Each task's answer is the last one's answer plus what this task adds (one world that grows). */
(function(root){
const N=v=>({op:"num",v}), V=name=>({op:"var",name});
const add=(prog,...hs)=>({handlers:[...prog.handlers.map(h=>({...h,body:[...h.body]})),...hs]});
const push=(prog,ev,stmts,match=()=>true)=>({handlers:prog.handlers.map(h=>h.ev===ev&&match(h)?{...h,body:[...h.body,...stmts]}:{...h,body:[...h.body]})});
function build(track){
  const hard=track==="hard", T=[]; let p={handlers:[]}, hid=1; const H=(ev,body,x={})=>({id:"h"+(hid++),ev,body,...x});
  const ART=new Set();   // the sprites the kid has drawn so far (the ציורים tab)
  const task=(t,next)=>{ p=next(p); (t.draws||[]).forEach(k=>ART.add(k)); const sol=JSON.parse(JSON.stringify(p)), art=[...ART]; T.push({...t, n:T.length+1, art, solution:()=>JSON.parse(JSON.stringify(sol))}); };
  task({title:"עולם חדש", learn:[["אירועים",1],["פירוק בעיה",1]],
    how:"גרור **כאשר המשחק מתחיל** מ״אירועים״. לתוכו גרור **רקע** ובחר עולם, ואז **צור שחקן** מ״דמויות״, במקום x 2 ו-y 5.",
    task:"בנה עולם: רקע לבחירתך, ושחקן שמופיע כשהמשחק מתחיל.",
    goals:[{t:"בחרת רקע",test:s=>s.bgSet},{t:"יש שחקן בעולם",test:s=>s.made.player>=1}]},
    q=>add(q,H("start",[{op:"bg",name:"desert"},{op:"create",kind:"player",x:N(2),y:N(5)}])));
  task({title:"הדמות שלי", learn:[["עיצוב",1]], draws:["player"],
    how:"עבור ללשונית **ציורים** למעלה, בחר **שחקן**, וצייר אותו כמו שאתה רוצה. הוא יופיע כך במשחק.",
    task:"צייר את השחקן שלך בלשונית ״ציורים״.",
    goals:[{t:"ציירת את השחקן",test:s=>!!(s.art&&s.art.player)}]}, q=>q);
  task({title:"תנועה", learn:[["הלולאה של המשחק",1]],
    how:"גרור **בכל צעד** מ״אירועים״, ולתוכו **הזז את השחקן צעד קדימה** מ״דמויות״. לחץ ▶ ותראה אותו זז.",
    task:"השחקן עומד במקום. גרום לו לזוז כל הזמן.",
    goals:[{t:"השחקן זז 10 צעדים",test:s=>s.moves>=10}]},
    q=>add(q,H("step",[{op:"forward",sel:"player"}])));
  task({title:"שליטה", learn:[["אירועים",1],["קואורדינטות",1]],
    how:"מ״שליטה״ גרור **כאשר מחליקים**, ולתוכו **כוון את השחקן כיוון ההחלקה**. החלק על המסך או לחץ על החצים.",
    task:"תן לשחקן לפנות לכיוון שמחליקים.",
    goals:[{t:"השחקן פנה ל-3 כיוונים",test:s=>s.dirs.size>=3}]},
    q=>add(q,H("swipe",[{op:"dir",sel:"player",dir:"swipe"}])));
  task({title:"אוכל ונקודות", learn:[["התנגשויות",1],["משתנים",1]],
    how:"לתוך **כאשר המשחק מתחיל** הוסף **צור אוכל במקום אקראי**. גרור **כאשר שחקן נוגע ב- אוכל**, ולתוכו **שנה נקודות ב- 1** ו**העבר את הדמות האחרת למקום אקראי**.",
    task:"שים אוכל בעולם. כל אכילה שווה נקודה, והאוכל קופץ למקום חדש.",
    goals:[{t:"3 נקודות",test:s=>s.maxScore>=3}]},
    q=>add(push(q,"start",[{op:"createRand",kind:"food"}]),H("touch",[{op:"score",n:N(1)},{op:"goRand",sel:"other"}],{a:"player",b:"food"})));
  if(!hard) task({title:"זנב", learn:[["רשימות",1],["משתנים",1]],
    how:"לתוך **כאשר שחקן נוגע ב- אוכל** גרור **זנב ל- הדמות הזו באורך** מ״דמויות״. לחריץ של האורך גרור **נקודות** מ״ניקוד וחיים״. כל אכילה, הזנב גדל.",
    task:"השחקן אוכל ונשאר קטן. תן לו זנב שאורכו כמו הנקודות.",
    goals:[{t:"זנב באורך 5",test:s=>s.maxTail>=5}]},
    q=>push(q,"touch",[{op:"tail",sel:"self",n:{op:"score"}}],h=>h.b==="food"));
  else task({title:"זנב משלי", learn:[["משתנים",2],["חשבון בקוד",2]],
    task:"צור משתנה ״אורך״ שמתחיל ב-2 וגדל בכל אכילה, והזנב של השחקן באורך הזה.",
    how:"ב״משתנים״ לחץ ״משתנה חדש״ וקרא לו אורך. לתוך **כאשר המשחק מתחיל** הוסף **קבע אורך ל- 2**. לתוך **כאשר שחקן נוגע ב- אוכל** הוסף **שנה אורך ב- 1** ו**זנב ל- הדמות הזו באורך**, ולחריץ גרור **אורך**.",
    goals:[{t:"זנב באורך 5",test:s=>s.maxTail>=5}]},
    q=>push(push(q,"start",[{op:"setVar",name:"אורך",v:N(2)}]),"touch",[{op:"changeVar",name:"אורך",v:N(1)},{op:"tail",sel:"self",n:V("אורך")}],h=>h.b==="food"));
  task({title:"מכשולים", learn:[["חזור N פעמים",1],["התנגשויות",1]],
    how:"לתוך **כאשר המשחק מתחיל** גרור **חזור 5 פעמים** מ״לולאות״, ובתוכו **צור מכשול במקום אקראי**. גרור **כאשר שחקן נוגע ב- מכשול**, ולתוכו **שנה חיים ב- -1** ו**הסר את הדמות האחרת**.",
    task:"פזר 5 מכשולים בעזרת לולאה. כל מכשול שהשחקן פוגע בו מוריד חיים ונעלם.",
    goals:[{t:"5 מכשולים בעולם",test:s=>s.maxWalls>=5},{t:"6 נקודות",test:s=>s.maxScore>=6}]},
    q=>add(push(q,"start",[{op:"repeat",n:N(5),body:[{op:"createRand",kind:"wall"}]}]),H("touch",[{op:"lives",n:N(-1)},{op:"remove",sel:"other"}],{a:"player",b:"wall"})));
  if(hard) task({title:"אויב", learn:[["אם / אחרת",1],["אקראי",1],["זמן",1]],
    how:"לתוך **כאשר המשחק מתחיל** הוסף **צור אויב במקום אקראי**. גרור **כל 1 שניות**, ולתוכו **כוון את האויבים אקראי** ו**הזז את האויבים צעד קדימה**. גרור **כאשר שחקן נוגע ב- אויב**, ולתוכו **אם אז בכל מקרה אחר**: בחריץ **חיים > 1**, בתוכו **שנה חיים ב- -1** ו**העבר את הדמות האחרת למקום אקראי**, וב״בכל מקרה אחר״ **סוף המשחק**.",
    task:"הוסף אויב שזז לכיוון אקראי כל שנייה. אם הוא פוגע בשחקן: כשיש יותר מלב אחד יורד לב, אחרת המשחק נגמר.",
    goals:[{t:"האויב זז",test:s=>s.enemyMoves>=3},{t:"8 נקודות",test:s=>s.maxScore>=8}]},
    q=>add(push(q,"start",[{op:"createRand",kind:"enemy"}]),H("every",[{op:"dir",sel:"enemy",dir:"random"},{op:"forward",sel:"enemy"}],{n:1}),
      H("touch",[{op:"if",cases:[{cond:{op:"cmp",o:">",a:{op:"lives"},b:N(1)},body:[{op:"lives",n:N(-1)},{op:"goRand",sel:"other"}]}],else:[{op:"over"}]}],{a:"player",b:"enemy"})));
  task({title:"ניצחון", learn:[["תנאים",1],["השוואה",1]],
    how:"לתוך **בכל צעד** גרור **אם אז אחרת, אם אז** מ״לוגיקה״. בחריץ הראשון **נקודות ≥ 10**, ובתוכו **ניצחון**. בחריץ השני **חיים = 0**, ובתוכו **סוף המשחק**.",
    task:"המשחק צריך סוף: ניצחון ב-10 נקודות, והפסד כשהחיים נגמרים.",
    goals:[{t:"ניצחת ב-10 נקודות",test:s=>s.won&&s.maxScore>=10}]},
    q=>push(q,"step",[{op:"if",cases:[{cond:{op:"cmp",o:">=",a:{op:"score"},b:N(10)},body:[{op:"win"}]},{cond:{op:"cmp",o:"=",a:{op:"lives"},b:N(0)},body:[{op:"over"}]}]}]));
  if(hard) task({title:"מטבעות", learn:[["וגם / או / לא",1],["משתנים",2]],
    how:"ב״משתנים״ לחץ ״משתנה חדש״ וקרא לו מטבעות. גרור **כל 5 שניות**, ולתוכו **צור מטבע במקום אקראי**. גרור **כאשר שחקן נוגע ב- מטבע**, ולתוכו **שנה מטבעות ב- 1**, **הסר את הדמות האחרת**, ו**אם אז** עם **מטבעות = 2 וגם חיים ≥ 2**: בתוכו **הודעה** ו**שנה נקודות ב- 5**.",
    task:"כל 5 שניות מופיע מטבע. סופרים מטבעות במשתנה. כשאספת 2 מטבעות וגם יש לך לפחות 2 חיים: הודעה ו-5 נקודות בונוס.",
    goals:[{t:"אספת 2 מטבעות",test:s=>(s.coins||0)>=2}]},
    q=>add(q,H("every",[{op:"createRand",kind:"coin"}],{n:5}),
      H("touch",[{op:"changeVar",name:"מטבעות",v:N(1)},{op:"remove",sel:"other"},{op:"if",cases:[{cond:{op:"and",a:{op:"cmp",o:"=",a:V("מטבעות"),b:N(2)},b:{op:"cmp",o:">=",a:{op:"lives"},b:N(2)}},body:[{op:"say",v:{op:"text",v:"אוצר!"}},{op:"score",n:N(5)}]}]}],{a:"player",b:"coin"})));
  // guess before running (as 1.0): a question about what happens NOW, before this task's blocks; the first run shows the answer
  const PRED={"עולם חדש":{q:"מה יופיע על המסך כשתלחץ ▶?",opts:[{t:"שחקן ורקע",id:"yes"},{t:"עולם ריק",id:"no"}],right:"no",check:s=>s.made.player?"yes":"no"},
    "תנועה":{q:"מה יעשה השחקן כשתלחץ ▶?",opts:[{t:"ילך קדימה",id:"go"},{t:"יעמוד במקום",id:"still"}],right:"still",check:s=>s.moves>0?"go":"still"},
    "שליטה":{q:"מה יקרה כשתחליק על המסך?",opts:[{t:"השחקן יפנה",id:"turn"},{t:"לא יקרה כלום",id:"none"}],right:"none",check:s=>s.dirs.size>1?"turn":"none"},
    "אוכל ונקודות":{q:"מה יקרה כשהשחקן ייגע באוכל?",opts:[{t:"נקבל נקודה",id:"point"},{t:"לא יקרה כלום",id:"none"}],right:"none",check:s=>s.maxScore>0?"point":"none"},
    "זנב":{q:"מה יקרה לשחקן כשיאכל?",opts:[{t:"יגדל לו זנב",id:"tail"},{t:"יישאר קטן",id:"small"}],right:"small",check:s=>s.maxTail>0?"tail":"small"},
    "מכשולים":{q:"כמה מכשולים יש עכשיו בעולם?",opts:[{t:"אף אחד",id:"none"},{t:"חמישה",id:"five"}],right:"none",check:s=>s.maxWalls>0?"five":"none"},
    "ניצחון":{q:"מה יקרה כשיהיו 10 נקודות?",opts:[{t:"ניצחון",id:"win"},{t:"המשחק ימשיך",id:"go"}],right:"go",check:s=>s.won?"win":"go"}};
  PRED["זנב משלי"]=PRED["זנב"];
  for(const t of T) if(PRED[t.title]) t.predict=PRED[t.title];
  return T;
}
// what a game has shown so far (goals are checked on this, never on which blocks exist)
function newStats(art){ return {art:Object.fromEntries((art||[]).map(k=>[k,true])), bgSet:false, made:{}, moves:0, dirs:new Set(), maxScore:0, maxTail:0, maxWalls:0, enemyMoves:0, coins:0, won:false, over:false, steps:0}; }
function addStats(st, S, ev, before){
  const p=S.sprites.find(s=>s.kind==="player"), e=S.sprites.find(s=>s.kind==="enemy");
  if(S.bg!=="jungle"||ev.bg) st.bgSet=st.bgSet||S.bg!=="jungle";
  for(const s of S.sprites) st.made[s.kind]=Math.max(st.made[s.kind]||0,S.sprites.filter(x=>x.kind===s.kind).length);
  if(p&&before.p&&(p.x!==before.p[0]||p.y!==before.p[1])) st.moves++;
  if(p) st.dirs.add(p.dir), st.maxTail=Math.max(st.maxTail,p.trail.length);
  if(e&&before.e&&(e.x!==before.e[0]||e.y!==before.e[1])) st.enemyMoves++;
  st.maxScore=Math.max(st.maxScore,S.score); st.maxWalls=Math.max(st.maxWalls,S.sprites.filter(s=>s.kind==="wall").length);
  if(ev.touch) st.coins+=ev.touch.filter(t=>t==="player>coin").length;
  st.won=st.won||S.won; st.over=st.over||S.over; st.steps=S.steps;
}
const snap=S=>{ const p=S.sprites.find(s=>s.kind==="player"), e=S.sprites.find(s=>s.kind==="enemy"); return {p:p&&[p.x,p.y], e:e&&[e.x,e.y]}; };
// the QA player: swipes toward the nearest food or coin, and never into a wall, an enemy or a tail if another way is free
function bot(S, i){
  const p=S.sprites.find(s=>s.kind==="player"); if(!p) return null;
  const E=root.WorldEngine, goal=S.sprites.filter(s=>s.kind==="food"||s.kind==="coin").sort((a,b)=>(Math.abs(a.x-p.x)+Math.abs(a.y-p.y))-(Math.abs(b.x-p.x)+Math.abs(b.y-p.y)))[0];
  const bad=(x,y)=>S.sprites.some(s=>(s.kind==="wall"||s.kind==="enemy")&&s.x===x&&s.y===y)||S.sprites.some(s=>s.trail.slice(0,-1).some(t=>t[0]===x&&t[1]===y));
  const opts=Object.keys(E.DIRS).filter(d=>!(p.tail>0&&d===E.OPP[p.dir])).map(d=>{ const [dx,dy]=E.DIRS[d], x=(p.x+dx+E.W)%E.W, y=(p.y+dy+E.H)%E.H;
    return {d, bad:bad(x,y), dist:goal?Math.abs(goal.x-x)+Math.abs(goal.y-y):0}; }).sort((a,b)=>(a.bad-b.bad)||(a.dist-b.dist));
  if(i===2) return "up"; if(i===4) return "left";      // shows the controls once
  return opts[0]&&opts[0].d!==p.dir?opts[0].d:null;
}
root.KLTasks={build,newStats,addStats,snap,bot};
})(typeof window!=="undefined"?window:globalThis);
