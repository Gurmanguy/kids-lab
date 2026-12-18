/* Kids Lab 2.0 · the blocks (Hebrew, right to left), the categories, and the bridge both ways:
   workspace → program tree (what the engine runs) and program tree → workspace (to load a world, e.g. a task's answer). */
(function(root){
const COL={text:"#4a8fa8",ev:"#2bae66",sprite:"#4f63e6",ctrl:"#d8431f",game:"#8a4fd6",info:"#e0567a",logic:"#3f8cff",loop:"#1f9e57",var:"#e2416f",math:"#9b59d0"};
const SEL=[["השחקן","player"],["האוכל","food"],["המכשולים","wall"],["האויבים","enemy"],["המטבעות","coin"],["הדמות הזו","self"],["הדמות האחרת","other"]];
const KIND=[["שחקן","player"],["אוכל","food"],["מכשול","wall"],["אויב","enemy"],["מטבע","coin"]];
const TOUCHB=[...KIND,["זנב","tail"]];
const DIR=[["כיוון ההחלקה","swipe"],["למעלה","up"],["למטה","down"],["ימינה","right"],["שמאלה","left"],["אקראי","random"]];
const BG=[["ג׳ונגל","jungle"],["מקדש במדבר","desert"],["עיר ניאון","neon"],["חלל","space"]];   // the 4 worlds of 1.0 (the screen has their art)
const IC={"start": "data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A//www.w3.org/2000/svg%22%20viewBox%3D%22-9%200%2033%2024%22%20fill%3D%22none%22%20stroke%3D%22%23fff%22%20stroke-width%3D%222.4%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Cpath%20d%3D%22M5%2021V4M5%204h11l-2%204%202%204H5%22/%3E%3C/svg%3E", "step": "data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A//www.w3.org/2000/svg%22%20viewBox%3D%22-9%200%2033%2024%22%20fill%3D%22none%22%20stroke%3D%22%23fff%22%20stroke-width%3D%222.4%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Cpath%20d%3D%22M20%2012a8%208%200%201%201-2.3-5.7M20%204v5h-5%22/%3E%3C/svg%3E", "every": "data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A//www.w3.org/2000/svg%22%20viewBox%3D%22-9%200%2033%2024%22%20fill%3D%22none%22%20stroke%3D%22%23fff%22%20stroke-width%3D%222.4%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Ccircle%20cx%3D%2212%22%20cy%3D%2213%22%20r%3D%228%22/%3E%3Cpath%20d%3D%22M12%209v4l3%202M10%202h4%22/%3E%3C/svg%3E", "swipe": "data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A//www.w3.org/2000/svg%22%20viewBox%3D%22-9%200%2033%2024%22%20fill%3D%22none%22%20stroke%3D%22%23fff%22%20stroke-width%3D%222.4%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Cpath%20d%3D%22M3%2012h13M12%208l4%204-4%204%22/%3E%3Cpath%20d%3D%22M20%205v14%22/%3E%3C/svg%3E", "tap": "data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A//www.w3.org/2000/svg%22%20viewBox%3D%22-9%200%2033%2024%22%20fill%3D%22none%22%20stroke%3D%22%23fff%22%20stroke-width%3D%222.4%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Ccircle%20cx%3D%2212%22%20cy%3D%2212%22%20r%3D%223%22/%3E%3Ccircle%20cx%3D%2212%22%20cy%3D%2212%22%20r%3D%228%22/%3E%3C/svg%3E", "touch": "data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A//www.w3.org/2000/svg%22%20viewBox%3D%22-9%200%2033%2024%22%20fill%3D%22none%22%20stroke%3D%22%23fff%22%20stroke-width%3D%222.4%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Ccircle%20cx%3D%228%22%20cy%3D%2212%22%20r%3D%225%22/%3E%3Ccircle%20cx%3D%2216%22%20cy%3D%2212%22%20r%3D%225%22/%3E%3C/svg%3E"};
const img=k=>({type:"field_image",src:IC[k],width:23,height:17,alt:""});
const num=(name)=>({type:"input_value",name,check:"Number"});
const DEFS=[
  // events: a hat with a place for blocks inside
  {type:"ev_start",message0:"%1 כאשר המשחק מתחיל %2 %3",args0:[img("start"),{type:"input_dummy"},{type:"input_statement",name:"DO"}],colour:COL.ev,tooltip:"קורה פעם אחת, בהתחלה"},
  {type:"ev_step",message0:"%1 בכל צעד %2 %3",args0:[img("step"),{type:"input_dummy"},{type:"input_statement",name:"DO"}],colour:COL.ev,tooltip:"קורה 5 פעמים בשנייה"},
  {type:"ev_every",message0:"%1 כל %2 שניות %3 %4",args0:[img("every"),{type:"field_number",name:"N",value:5,min:1,max:60,precision:1},{type:"input_dummy"},{type:"input_statement",name:"DO"}],colour:COL.ev},
  {type:"ev_swipe",message0:"%1 כאשר מחליקים %2 %3",args0:[img("swipe"),{type:"input_dummy"},{type:"input_statement",name:"DO"}],colour:COL.ctrl,tooltip:"החלקה על המסך, או חץ במקלדת"},
  {type:"ev_tap",message0:"%1 כאשר נוגעים במסך %2 %3",args0:[img("tap"),{type:"input_dummy"},{type:"input_statement",name:"DO"}],colour:COL.ctrl,tooltip:"נגיעה במסך (או לחיצה בעכבר)"},
  {type:"tap_x",message0:"%1 של הנגיעה",args0:[{type:"field_label",text:"x"}],output:"Number",colour:COL.ctrl},{type:"tap_y",message0:"%1 של הנגיעה",args0:[{type:"field_label",text:"y"}],output:"Number",colour:COL.ctrl},
  {type:"ev_touch",message0:"%1 כאשר %2 נוגע ב- %3 %4 %5",args0:[img("touch"),{type:"field_dropdown",name:"A",options:KIND},{type:"field_dropdown",name:"B",options:[TOUCHB[1],TOUCHB[0],...TOUCHB.slice(2)]},{type:"input_dummy"},{type:"input_statement",name:"DO"}],colour:COL.ev},
  // sprites
  {type:"spr_create",message0:"צור %1 ב- %2 %3 %4 %5",args0:[{type:"field_dropdown",name:"KIND",options:KIND},{type:"field_label",text:"x"},num("X"),{type:"field_label",text:"y"},num("Y")],inputsInline:true,previousStatement:null,nextStatement:null,colour:COL.sprite},
  {type:"spr_create_rand",message0:"צור %1 במקום אקראי",args0:[{type:"field_dropdown",name:"KIND",options:KIND}],previousStatement:null,nextStatement:null,colour:COL.sprite},
  {type:"spr_dir",message0:"כוון את %1 %2",args0:[{type:"field_dropdown",name:"SEL",options:SEL},{type:"field_dropdown",name:"DIR",options:DIR}],previousStatement:null,nextStatement:null,colour:COL.sprite},
  {type:"spr_forward",message0:"הזז את %1 צעד קדימה",args0:[{type:"field_dropdown",name:"SEL",options:SEL}],previousStatement:null,nextStatement:null,colour:COL.sprite},
  {type:"spr_gorand",message0:"העבר את %1 למקום אקראי",args0:[{type:"field_dropdown",name:"SEL",options:SEL}],previousStatement:null,nextStatement:null,colour:COL.sprite},
  {type:"spr_remove",message0:"הסר את %1",args0:[{type:"field_dropdown",name:"SEL",options:SEL}],previousStatement:null,nextStatement:null,colour:COL.sprite},
  {type:"spr_setxy",message0:"שים את %1 ב- %2 %3 %4 %5",args0:[{type:"field_dropdown",name:"SEL",options:SEL},{type:"field_label",text:"x"},num("X"),{type:"field_label",text:"y"},num("Y")],inputsInline:true,previousStatement:null,nextStatement:null,colour:COL.sprite},
  {type:"spr_changexy",message0:"שנה %1 של %2 ב- %3",args0:[{type:"field_dropdown",name:"AXIS",options:[["x","x"],["y","y"]]},{type:"field_dropdown",name:"SEL",options:SEL},num("N")],inputsInline:true,previousStatement:null,nextStatement:null,colour:COL.sprite},
  {type:"spr_x",message0:"%1 של %2",args0:[{type:"field_label",text:"x"},{type:"field_dropdown",name:"SEL",options:SEL}],output:"Number",colour:COL.sprite},
  {type:"spr_y",message0:"%1 של %2",args0:[{type:"field_label",text:"y"},{type:"field_dropdown",name:"SEL",options:SEL}],output:"Number",colour:COL.sprite},
  {type:"logic_touching",message0:"%1 נוגע ב- %2",args0:[{type:"field_dropdown",name:"A",options:KIND},{type:"field_dropdown",name:"B",options:TOUCHB}],output:"Boolean",colour:COL.logic},
  {type:"game_speed",message0:"קצב המשחק %1",args0:[num("N")],inputsInline:true,previousStatement:null,nextStatement:null,colour:COL.game,tooltip:"1 איטי, 10 מהיר"},
  {type:"spr_tail",message0:"זנב ל- %1 באורך %2",args0:[{type:"field_dropdown",name:"SEL",options:SEL},num("N")],inputsInline:true,previousStatement:null,nextStatement:null,colour:COL.sprite},
  // game
  {type:"game_bg",message0:"רקע %1",args0:[{type:"field_dropdown",name:"BG",options:BG}],previousStatement:null,nextStatement:null,colour:COL.game},
  {type:"game_say",message0:"הודעה %1",args0:[{type:"input_value",name:"TEXT"}],inputsInline:true,previousStatement:null,nextStatement:null,colour:COL.game},
  {type:"game_over",message0:"סוף המשחק",previousStatement:null,colour:COL.game},
  {type:"game_win",message0:"ניצחון",previousStatement:null,colour:COL.game},
  // score and lives
  {type:"info_score_add",message0:"שנה נקודות ב- %1",args0:[num("N")],inputsInline:true,previousStatement:null,nextStatement:null,colour:COL.info},
  {type:"info_lives_add",message0:"שנה חיים ב- %1",args0:[num("N")],inputsInline:true,previousStatement:null,nextStatement:null,colour:COL.info},
  {type:"info_score",message0:"נקודות",output:"Number",colour:COL.info},
  {type:"info_lives",message0:"חיים",output:"Number",colour:COL.info},
  {type:"info_count",message0:"מספר %1",args0:[{type:"field_dropdown",name:"KIND",options:KIND}],output:"Number",colour:COL.info},
];
const shadowNum=(n)=>({shadow:{type:"math_number",fields:{NUM:n}}});
// the categories (each in its color); a category opens a drawer of its blocks
const TOOLBOX={kind:"categoryToolbox",contents:[
  {kind:"category",name:"אירועים",colour:COL.ev,contents:["ev_start","ev_step","ev_every","ev_touch"].map(t=>({kind:"block",type:t}))},
  {kind:"category",name:"שליטה",colour:COL.ctrl,contents:[{kind:"block",type:"ev_swipe"},{kind:"block",type:"ev_tap"},{kind:"block",type:"tap_x"},{kind:"block",type:"tap_y"},{kind:"block",type:"spr_dir"}]},
  {kind:"category",name:"דמויות",colour:COL.sprite,contents:[{kind:"block",type:"spr_create",inputs:{X:shadowNum(2),Y:shadowNum(5)}},{kind:"block",type:"spr_create_rand"},{kind:"block",type:"spr_dir"},{kind:"block",type:"spr_forward"},{kind:"block",type:"spr_gorand"},{kind:"block",type:"spr_remove"},{kind:"block",type:"spr_tail",inputs:{N:shadowNum(3)}},
     {kind:"block",type:"spr_setxy",inputs:{X:shadowNum(10),Y:shadowNum(5)}},{kind:"block",type:"spr_changexy",inputs:{N:shadowNum(1)}},{kind:"block",type:"spr_x"},{kind:"block",type:"spr_y"}]},
  {kind:"category",name:"משחק",colour:COL.game,contents:[{kind:"block",type:"game_bg"},{kind:"block",type:"game_say",inputs:{TEXT:{shadow:{type:"text",fields:{TEXT:"כל הכבוד!"}}}}},{kind:"block",type:"game_speed",inputs:{N:shadowNum(5)}},{kind:"block",type:"game_over"},{kind:"block",type:"game_win"}]},
  {kind:"category",name:"ניקוד וחיים",colour:COL.info,contents:[{kind:"block",type:"info_score_add",inputs:{N:shadowNum(1)}},{kind:"block",type:"info_lives_add",inputs:{N:shadowNum(-1)}},{kind:"block",type:"info_score"},{kind:"block",type:"info_lives"},{kind:"block",type:"info_count"}]},
  {kind:"category",name:"לוגיקה",colour:COL.logic,contents:[{kind:"block",type:"controls_if"},{kind:"block",type:"controls_if",extraState:{hasElse:true}},{kind:"block",type:"controls_if",extraState:{elseIfCount:1,hasElse:true}},
     {kind:"block",type:"logic_compare",inputs:{A:shadowNum(0),B:shadowNum(0)}},{kind:"block",type:"logic_touching"},{kind:"block",type:"logic_operation"},{kind:"block",type:"logic_negate"},{kind:"block",type:"logic_boolean"}]},
  {kind:"category",name:"לולאות",colour:COL.loop,contents:[{kind:"block",type:"controls_repeat_ext",inputs:{TIMES:shadowNum(5)}},{kind:"block",type:"controls_whileUntil"}]},
  {kind:"category",name:"משתנים",colour:COL.var,custom:"VARIABLE"},
  {kind:"category",name:"חשבון",colour:COL.math,contents:[{kind:"block",type:"math_number"},{kind:"block",type:"math_arithmetic",inputs:{A:shadowNum(1),B:shadowNum(1)}},{kind:"block",type:"math_random_int",inputs:{FROM:shadowNum(1),TO:shadowNum(10)}},{kind:"block",type:"math_modulo",inputs:{DIVIDEND:shadowNum(10),DIVISOR:shadowNum(3)}}]},
  {kind:"category",name:"טקסט",colour:COL.text,contents:[{kind:"block",type:"text"},{kind:"block",type:"text_join"}]},
]};
function install(Blockly){
  Blockly.defineBlocksWithJsonArray(DEFS);
  // the built-in blocks take our colors
  const hue={controls_if:COL.logic,logic_compare:COL.logic,logic_operation:COL.logic,logic_negate:COL.logic,logic_boolean:COL.logic,controls_repeat_ext:COL.loop,controls_whileUntil:COL.loop,math_modulo:COL.math,text:COL.text,text_join:COL.text,math_number:COL.math,math_arithmetic:COL.math,math_random_int:COL.math,variables_get:COL.var,variables_set:COL.var,math_change:COL.var};
  for(const [t,c] of Object.entries(hue)){ const b=Blockly.Blocks[t]; if(!b) continue; const init=b.init; b.init=function(){ init.call(this); this.setColour(c); }; }
}
// ---------- workspace → program
const EV={ev_start:"start",ev_step:"step",ev_every:"every",ev_swipe:"swipe",ev_touch:"touch",ev_tap:"tap"};
const CMP={EQ:"=",NEQ:"!=",LT:"<",LTE:"<=",GT:">",GTE:">="}, ARI={ADD:"+",MINUS:"-",MULTIPLY:"*",DIVIDE:"/"};
function expr(b){
  if(!b) return {op:"num",v:0};
  const t=b.type, I=n=>expr(b.getInputTargetBlock(n));
  switch(t){
    case "math_number": return {op:"num",v:Math.round(Number(b.getFieldValue("NUM"))||0)};
    case "logic_boolean": return {op:"bool",v:b.getFieldValue("BOOL")==="TRUE"};
    case "variables_get": return {op:"var",name:b.getField("VAR").getText()};
    case "info_score": return {op:"score"}; case "info_lives": return {op:"lives"};
    case "info_count": return {op:"count",kind:b.getFieldValue("KIND")};
    case "math_random_int": return {op:"rand",a:I("FROM"),b:I("TO")};
    case "math_arithmetic": return {op:"arith",o:ARI[b.getFieldValue("OP")]||"+",a:I("A"),b:I("B")};
    case "logic_compare": return {op:"cmp",o:CMP[b.getFieldValue("OP")]||"=",a:I("A"),b:I("B")};
    case "logic_operation": return {op:b.getFieldValue("OP")==="OR"?"or":"and",a:I("A"),b:I("B")};
    case "logic_negate": return {op:"not",a:I("BOOL")};
    case "tap_x": return {op:"tapX"}; case "tap_y": return {op:"tapY"};
    case "logic_touching": return {op:"touching",a:b.getFieldValue("A"),b:b.getFieldValue("B")};
    case "spr_x": return {op:"posX",sel:b.getFieldValue("SEL")}; case "spr_y": return {op:"posY",sel:b.getFieldValue("SEL")};
    case "math_modulo": return {op:"arith",o:"%",a:I("DIVIDEND"),b:I("DIVISOR")};
    case "text": return {op:"text",v:b.getFieldValue("TEXT")};
    case "text_join": { const parts=[]; for(let i=0;b.getInput("ADD"+i);i++) parts.push(I("ADD"+i)); if(!parts.length) return {op:"text",v:""}; return parts.slice(1).reduce((a,c)=>({op:"join",a,b:c}),parts[0]); }
  }
  return {op:"num",v:0};
}
function stmts(b){ const out=[]; for(;b;b=b.getNextBlock()){ if(typeof b.isEnabled==="function" && b.isEnabled()===false) continue; const s=stmt(b); if(s) out.push(s); } return out; }
function stmt(b){
  const f=n=>b.getFieldValue(n), I=n=>expr(b.getInputTargetBlock(n)), D=n=>stmts(b.getInputTargetBlock(n));
  switch(b.type){
    case "spr_create": return {op:"create",kind:f("KIND"),x:I("X"),y:I("Y")};
    case "spr_create_rand": return {op:"createRand",kind:f("KIND")};
    case "spr_dir": return {op:"dir",sel:f("SEL"),dir:f("DIR")};
    case "spr_forward": return {op:"forward",sel:f("SEL")};
    case "spr_gorand": return {op:"goRand",sel:f("SEL")};
    case "spr_remove": return {op:"remove",sel:f("SEL")};
    case "spr_tail": return {op:"tail",sel:f("SEL"),n:I("N")};
    case "game_bg": return {op:"bg",name:f("BG")};
    case "game_say": return {op:"say",v:I("TEXT")};
    case "spr_setxy": return {op:"setXY",sel:f("SEL"),x:I("X"),y:I("Y")};
    case "spr_changexy": return {op:"changeXY",sel:f("SEL"),axis:f("AXIS"),n:I("N")};
    case "game_speed": return {op:"speed",n:I("N")};
    case "controls_whileUntil": return {op:"while",until:f("MODE")==="UNTIL",cond:I("BOOL"),body:D("DO")};
    case "game_over": return {op:"over"}; case "game_win": return {op:"win"};
    case "info_score_add": return {op:"score",n:I("N")};
    case "info_lives_add": return {op:"lives",n:I("N")};
    case "variables_set": return {op:"setVar",name:b.getField("VAR").getText(),v:I("VALUE")};
    case "math_change": return {op:"changeVar",name:b.getField("VAR").getText(),v:I("DELTA")};
    case "controls_repeat_ext": return {op:"repeat",n:I("TIMES"),body:D("DO")};
    case "controls_if": { const cases=[]; for(let i=0;b.getInput("IF"+i);i++) cases.push({cond:I("IF"+i),body:D("DO"+i)}); const o={op:"if",cases}; if(b.getInput("ELSE")) o.else=D("ELSE"); return o; }
  }
  return null;
}
function toProgram(ws){
  const handlers=[];
  for(const b of ws.getTopBlocks(true)){ const ev=EV[b.type]; if(!ev||(b.isEnabled&&!b.isEnabled())) continue;
    const h={id:b.id,ev,body:stmts(b.getInputTargetBlock("DO"))};
    if(ev==="every") h.n=Number(b.getFieldValue("N"))|0; if(ev==="touch"){ h.a=b.getFieldValue("A"); h.b=b.getFieldValue("B"); }
    handlers.push(h); }
  return {handlers};
}
// ---------- program → workspace (Blockly's own JSON), so a world or a task's answer can be shown as blocks
function toWorkspaceJson(prog){
  const vars=new Map(), vid=n=>{ if(!vars.has(n)) vars.set(n,"v"+(vars.size+1)); return vars.get(n); };
  const RC=Object.fromEntries(Object.entries(CMP).map(([k,v])=>[v,k])), RA=Object.fromEntries(Object.entries(ARI).map(([k,v])=>[v,k]));
  const E=(e,shadowOk=true)=>{ if(!e) return null; switch(e.op){
      case "num": return {type:"math_number",fields:{NUM:e.v}};
      case "bool": return {type:"logic_boolean",fields:{BOOL:e.v?"TRUE":"FALSE"}};
      case "var": return {type:"variables_get",fields:{VAR:{id:vid(e.name)}}};
      case "score": return {type:"info_score"}; case "lives": return {type:"info_lives"};
      case "count": return {type:"info_count",fields:{KIND:e.kind}};
      case "rand": return {type:"math_random_int",inputs:{FROM:V(e.a),TO:V(e.b)}};
      case "arith": return e.o==="%"?{type:"math_modulo",inputs:{DIVIDEND:V(e.a),DIVISOR:V(e.b)}}:{type:"math_arithmetic",fields:{OP:RA[e.o]},inputs:{A:V(e.a),B:V(e.b)}};
      case "cmp": return {type:"logic_compare",fields:{OP:RC[e.o]},inputs:{A:V(e.a),B:V(e.b)}};
      case "and": case "or": return {type:"logic_operation",fields:{OP:e.op.toUpperCase()},inputs:{A:V(e.a),B:V(e.b)}};
      case "not": return {type:"logic_negate",inputs:{BOOL:V(e.a)}};
      case "touching": return {type:"logic_touching",fields:{A:e.a,B:e.b}};
      case "tapX": return {type:"tap_x"}; case "tapY": return {type:"tap_y"};
      case "posX": return {type:"spr_x",fields:{SEL:e.sel}}; case "posY": return {type:"spr_y",fields:{SEL:e.sel}};
      case "text": return {type:"text",fields:{TEXT:e.v}};
      case "join": return {type:"text_join",extraState:{itemCount:2},inputs:{ADD0:V(e.a),ADD1:V(e.b)}}; } return null; };
  const V=e=>{ const b=E(e); if(!b) return undefined; return (e.op==="num"||e.op==="text")?{shadow:b}:{block:b}; };
  const S1=s=>{ switch(s.op){
      case "create": return {type:"spr_create",fields:{KIND:s.kind},inputs:{X:V(s.x),Y:V(s.y)}};
      case "createRand": return {type:"spr_create_rand",fields:{KIND:s.kind}};
      case "dir": return {type:"spr_dir",fields:{SEL:s.sel,DIR:s.dir}};
      case "forward": return {type:"spr_forward",fields:{SEL:s.sel}};
      case "goRand": return {type:"spr_gorand",fields:{SEL:s.sel}};
      case "remove": return {type:"spr_remove",fields:{SEL:s.sel}};
      case "tail": return {type:"spr_tail",fields:{SEL:s.sel},inputs:{N:V(s.n)}};
      case "bg": return {type:"game_bg",fields:{BG:s.name}};
      case "say": return {type:"game_say",inputs:{TEXT:V(s.v!=null?s.v:{op:"text",v:s.text||""})}};
      case "setXY": return {type:"spr_setxy",fields:{SEL:s.sel},inputs:{X:V(s.x),Y:V(s.y)}};
      case "changeXY": return {type:"spr_changexy",fields:{SEL:s.sel,AXIS:s.axis},inputs:{N:V(s.n)}};
      case "speed": return {type:"game_speed",inputs:{N:V(s.n)}};
      case "while": return {type:"controls_whileUntil",fields:{MODE:s.until?"UNTIL":"WHILE"},inputs:{BOOL:V(s.cond),DO:L(s.body)}};
      case "over": return {type:"game_over"}; case "win": return {type:"game_win"};
      case "score": return {type:"info_score_add",inputs:{N:V(s.n)}};
      case "lives": return {type:"info_lives_add",inputs:{N:V(s.n)}};
      case "setVar": return {type:"variables_set",fields:{VAR:{id:vid(s.name)}},inputs:{VALUE:V(s.v)}};
      case "changeVar": return {type:"math_change",fields:{VAR:{id:vid(s.name)}},inputs:{DELTA:V(s.v)}};
      case "repeat": return {type:"controls_repeat_ext",inputs:{TIMES:V(s.n),DO:L(s.body)}};
      case "if": { const inputs={}; s.cases.forEach((c,i)=>{ inputs["IF"+i]=V(c.cond); const d=L(c.body); if(d) inputs["DO"+i]=d; }); if(s.else){ const d=L(s.else); if(d) inputs.ELSE=d; }
        return {type:"controls_if",extraState:{elseIfCount:s.cases.length-1,hasElse:!!s.else},inputs}; } } return null; };
  const L=list=>{ let first=null, cur=null; for(const s of list||[]){ const b=S1(s); if(!b) continue; if(!first) first=b; else cur.next={block:b}; cur=b; } return first?{block:first}:undefined; };
  const TYPE={start:"ev_start",step:"ev_step",every:"ev_every",swipe:"ev_swipe",touch:"ev_touch",tap:"ev_tap"};
  let y=20; const size=l=>(l||[]).reduce((n,s)=>n+1+size(s.body)+(s.cases?s.cases.reduce((m,c)=>m+1+size(c.body),0)+size(s.else):0),0);
  const blocks=(prog.handlers||[]).map((h,i)=>{ const b={type:TYPE[h.ev],x:20,y,inputs:{}}; y+=70+size(h.body)*30; const d=L(h.body); if(d) b.inputs.DO=d;   // one column, top to bottom: the order the engine runs them
    if(h.ev==="every") b.fields={N:h.n}; if(h.ev==="touch") b.fields={A:h.a,B:h.b}; return b; });
  return {blocks:{languageVersion:0,blocks},variables:[...vars].map(([name,id])=>({name,id}))};
}
// the program as code, to read (the "קוד" tab)
function toCode(prog){
  const K={player:"Kind.Player",food:"Kind.Food",wall:"Kind.Wall",enemy:"Kind.Enemy",coin:"Kind.Coin",tail:"Kind.Tail"}, sel=s=>s==="self"?"sprite":s==="other"?"otherSprite":`sprites.all(${K[s]})`;
  const E=e=>{ if(!e) return "0"; switch(e.op){ case "num": return String(e.v); case "bool": return e.v?"true":"false"; case "text": return JSON.stringify(e.v); case "var": return e.name;
    case "score": return "info.score()"; case "lives": return "info.life()"; case "count": return `sprites.count(${K[e.kind]})`; case "rand": return `randint(${E(e.a)}, ${E(e.b)})`;
    case "arith": return `(${E(e.a)} ${e.o} ${E(e.b)})`; case "cmp": return `${E(e.a)} ${e.o==="="?"==":e.o} ${E(e.b)}`; case "and": return `(${E(e.a)} && ${E(e.b)})`; case "or": return `(${E(e.a)} || ${E(e.b)})`; case "not": return `!(${E(e.a)})`;
    case "join": return `${E(e.a)} + ${E(e.b)}`; case "touching": return `sprites.touching(${K[e.a]}, ${K[e.b]})`; case "posX": return `${sel(e.sel)}.x`; case "posY": return `${sel(e.sel)}.y`; case "tapX": return "tap.x"; case "tapY": return "tap.y"; } return "0"; };
  const L=(list,ind)=>(list||[]).map(s=>ind+S1(s,ind)).join("\n");
  const S1=(s,ind)=>{ switch(s.op){
    case "bg": return `scene.setWorld("${s.name}")`; case "create": return `sprites.create(${K[s.kind]}, ${E(s.x)}, ${E(s.y)})`; case "createRand": return `sprites.createRandom(${K[s.kind]})`;
    case "dir": return `${sel(s.sel)}.setDirection(${s.dir==="swipe"?"swipe":JSON.stringify(s.dir)})`; case "forward": return `${sel(s.sel)}.forward()`; case "goRand": return `${sel(s.sel)}.goRandom()`;
    case "remove": return `${sel(s.sel)}.destroy()`; case "tail": return `${sel(s.sel)}.setTail(${E(s.n)})`; case "setXY": return `${sel(s.sel)}.setPosition(${E(s.x)}, ${E(s.y)})`; case "changeXY": return `${sel(s.sel)}.${s.axis} += ${E(s.n)}`;
    case "score": return `info.changeScoreBy(${E(s.n)})`; case "lives": return `info.changeLifeBy(${E(s.n)})`; case "setVar": return `${s.name} = ${E(s.v)}`; case "changeVar": return `${s.name} += ${E(s.v)}`;
    case "say": return `game.say(${E(s.v!=null?s.v:{op:"text",v:s.text})})`; case "speed": return `game.setSpeed(${E(s.n)})`; case "over": return "game.over(false)"; case "win": return "game.over(true)";
    case "repeat": return `for (let i = 0; i < ${E(s.n)}; i++) {\n${L(s.body,ind+"    ")}\n${ind}}`;
    case "while": return `while (${s.until?"!":""}(${E(s.cond)})) {\n${L(s.body,ind+"    ")}\n${ind}}`;
    case "if": return s.cases.map((c,i)=>`${i?" else if":"if"} (${E(c.cond)}) {\n${L(c.body,ind+"    ")}\n${ind}}`).join("")+(s.else?` else {\n${L(s.else,ind+"    ")}\n${ind}}`:""); } return "//"; };
  const head=h=>({start:"game.onStart(() => {",step:"game.onUpdate(() => {",every:`game.onUpdateInterval(${h.n*1000}, () => {`,swipe:"controller.onSwipe(swipe => {",tap:"controller.onTap(tap => {",touch:`sprites.onOverlap(${K[h.a]}, ${K[h.b]}, (sprite, otherSprite) => {`})[h.ev];
  const vars=new Set(); JSON.stringify(prog,(k,v)=>{ if(v&&v.name&&(v.op==="var"||v.op==="setVar"||v.op==="changeVar")) vars.add(v.name); return v; });
  return [...[...vars].map(v=>`let ${v} = 0`),...(prog.handlers||[]).map(h=>`${head(h)}\n${L(h.body,"    ")}\n})`)].join("\n\n");
}
// the same program without block ids (to compare two programs)
const sortKeys=v=>Array.isArray(v)?v.map(sortKeys):v&&typeof v==="object"?Object.fromEntries(Object.keys(v).sort().map(k=>[k,sortKeys(v[k])])):v;
const plain=p=>JSON.stringify(sortKeys((p.handlers||[]).map(({id,...h})=>h)));
root.KLBlocks={COL,TOOLBOX,DEFS,install,toProgram,toWorkspaceJson,plain,toCode};
})(typeof window!=="undefined"?window:globalThis);
