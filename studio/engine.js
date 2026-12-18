/* Kids Lab 2.0 · the world engine. Runs a kid's block program (as a small tree, see blocks.js) in a world of 20 x 11 tiles.
   No screen here: the same steps, with whole numbers and a seeded random, so the screen can run it the same way later.
   One step: (start, once) → swipe handlers → every-step handlers → timers → touches (each pair once) . 5 steps a second. */
(function(root){
const W=20, H=11, RATE=5, LOOP_MAX=200, OPS_MAX=20000;
const DIRS={up:[0,-1],down:[0,1],left:[-1,0],right:[1,0]}, OPP={up:"down",down:"up",left:"right",right:"left"}, DIRN=["up","down","left","right"];
const KINDS=["player","food","wall","enemy","coin"];   // "tail" is the tiles a sprite leaves behind (a kind for touches only)
function xorshift(s){ let x=s>>>0||1; return ()=>{ x^=x<<13; x>>>=0; x^=x>>>17; x^=x<<5; x>>>=0; return x; }; }
function newWorld(seed){ const r=xorshift(seed||2026); return {seed:seed||2026, rng:r, sprites:[], vars:{}, score:0, lives:3, speed:5, over:false, won:false, steps:0, started:false, bg:"jungle", msg:null, nextId:1, ops:0}; }
const wrap=(x,y)=>[(x%W+W)%W,(y%H+H)%H];
function freeTile(S){ for(let k=0;k<400;k++){ const x=S.rng()%W, y=S.rng()%H; if(!S.sprites.some(s=>s.x===x&&s.y===y||(s.trail||[]).some(t=>t[0]===x&&t[1]===y))) return [x,y]; } return [0,0]; }
function select(S, sel, ctx){ if(sel==="self") return ctx.self?[ctx.self]:[]; if(sel==="other") return ctx.other?[ctx.other]:[]; return S.sprites.filter(s=>s.kind===sel); }
// ---------- values
function val(S, e, ctx){
  if(e==null) return 0; S.ops++;
  switch(e.op){
    case "num": return e.v|0;
    case "text": return String(e.v==null?"":e.v);
    case "join": return String(val(S,e.a,ctx))+String(val(S,e.b,ctx));
    case "touching": return S.sprites.some(a=>a.kind===e.a && (e.b==="tail" ? S.sprites.some(b=>onTrail(b,a.x,a.y)) : S.sprites.some(b=>b!==a&&b.kind===e.b&&at(b,a.x,a.y))));
    case "tapX": return ctx.tap?ctx.tap[0]:0; case "tapY": return ctx.tap?ctx.tap[1]:0;
    case "posX": { const s=select(S,e.sel,ctx)[0]; return s?s.x:0; }
    case "posY": { const s=select(S,e.sel,ctx)[0]; return s?s.y:0; }
    case "bool": return !!e.v;
    case "var": return S.vars[e.name]|0;
    case "score": return S.score; case "lives": return S.lives;
    case "count": return S.sprites.filter(s=>s.kind===e.kind).length;
    case "rand": { const a=val(S,e.a,ctx), b=val(S,e.b,ctx), lo=Math.min(a,b), hi=Math.max(a,b); return lo+S.rng()%(hi-lo+1); }
    case "arith": { const a=val(S,e.a,ctx), b=val(S,e.b,ctx); return e.o==="+"?a+b : e.o==="-"?a-b : e.o==="*"?a*b : e.o==="/"?(b?Math.trunc(a/b):0) : e.o==="%"?(b?((a%b)+b)%b:0) : 0; }
    case "cmp": { const a=val(S,e.a,ctx), b=val(S,e.b,ctx); return e.o==="="?a===b : e.o==="!="?a!==b : e.o==="<"?a<b : e.o==="<="?a<=b : e.o===">"?a>b : a>=b; }
    case "and": return !!val(S,e.a,ctx) && !!val(S,e.b,ctx);
    case "or": return !!val(S,e.a,ctx) || !!val(S,e.b,ctx);
    case "not": return !val(S,e.a,ctx);
  }
  return 0;
}
// ---------- statements
function run(S, list, ctx, ev){
  for(const st of list||[]){ if(S.over||S.won||S.ops>OPS_MAX) return; S.ops++;
    switch(st.op){
      case "bg": S.bg=st.name; break;
      case "create": { const [x,y]=wrap(val(S,st.x,ctx),val(S,st.y,ctx)); S.sprites.push({id:S.nextId++, kind:st.kind, x, y, dir:"right", trail:[], tail:0}); ev.created=(ev.created||0)+1; break; }
      case "createRand": { const [x,y]=freeTile(S); S.sprites.push({id:S.nextId++, kind:st.kind, x, y, dir:"right", trail:[], tail:0}); ev.created=(ev.created||0)+1; break; }
      case "dir": for(const s of select(S,st.sel,ctx)){ let d=st.dir; if(d==="swipe") d=ctx.swipe; else if(d==="random") d=DIRN[S.rng()%4];
          if(d && DIRS[d] && !(s.tail>0 && d===OPP[s.dir])) s.dir=d; } break;     // a sprite with a tail can't turn back into it
      case "forward": for(const s of select(S,st.sel,ctx)){ const [dx,dy]=DIRS[s.dir]; if(s.tail>0) s.trail.unshift([s.x,s.y]); [s.x,s.y]=wrap(s.x+dx,s.y+dy); s.trail.length=Math.min(s.trail.length,s.tail); ev.moved=true; } break;
      case "goRand": for(const s of select(S,st.sel,ctx)){ [s.x,s.y]=freeTile(S); } break;
      case "remove": { const gone=new Set(select(S,st.sel,ctx).map(s=>s.id)); S.sprites=S.sprites.filter(s=>!gone.has(s.id)); break; }
      case "tail": for(const s of select(S,st.sel,ctx)){ s.tail=Math.max(0,Math.min(60,val(S,st.n,ctx))); s.trail.length=Math.min(s.trail.length,s.tail); } break;
      case "score": S.score=Math.max(0,Math.min(9999,S.score+val(S,st.n,ctx))); ev.scored=true; break;
      case "lives": S.lives=Math.max(0,Math.min(99,S.lives+val(S,st.n,ctx))); ev.livesChanged=true; break;
      case "setVar": S.vars[st.name]=val(S,st.v,ctx)|0; break;
      case "changeVar": S.vars[st.name]=(S.vars[st.name]|0)+(val(S,st.v,ctx)|0); break;
      case "say": S.msg=String(st.v!=null?val(S,st.v,ctx):(st.text||"")).slice(0,40); ev.msg=S.msg; break;
      case "setXY": for(const s of select(S,st.sel,ctx)){ [s.x,s.y]=wrap(val(S,st.x,ctx),val(S,st.y,ctx)); } break;
      case "changeXY": for(const s of select(S,st.sel,ctx)){ const n=val(S,st.n,ctx); [s.x,s.y]=st.axis==="y"?wrap(s.x,s.y+n):wrap(s.x+n,s.y); } break;
      case "speed": S.speed=Math.max(1,Math.min(10,val(S,st.n,ctx))); break;
      case "while": { for(let k=0;k<LOOP_MAX&&!S.over&&!S.won&&(!!val(S,st.cond,ctx))!==!!st.until;k++) run(S,st.body,ctx,ev); break; }
      case "over": S.over=true; ev.over=true; break;
      case "win": S.won=true; ev.win=true; break;
      case "if": { let done=false; for(const c of st.cases){ if(val(S,c.cond,ctx)){ run(S,c.body,ctx,ev); done=true; break; } } if(!done&&st.else) run(S,st.else,ctx,ev); break; }
      case "repeat": { const n=Math.max(0,Math.min(LOOP_MAX,val(S,st.n,ctx))); for(let i=0;i<n&&!S.over&&!S.won;i++) run(S,st.body,ctx,ev); break; }
    }
  }
}
const at=(s,x,y)=>s.x===x&&s.y===y, onTrail=(s,x,y)=>(s.trail||[]).some(t=>t[0]===x&&t[1]===y);
function step(S, prog, input){
  const ev={input, fired:[]}; if(S.over||S.won) return ev; S.ops=0;
  const H_=(t)=>(prog.handlers||[]).filter(h=>h.ev===t);
  if(!S.started){ S.started=true; for(const h of H_("start")){ ev.fired.push(h.id); run(S,h.body,{},ev); } }
  if(input && DIRS[input]) for(const h of H_("swipe")){ ev.fired.push(h.id); run(S,h.body,{swipe:input},ev); }
  if(typeof input==="string" && input.startsWith("t:")){ const [tx,ty]=input.slice(2).split(",").map(Number); for(const h of H_("tap")){ ev.fired.push(h.id); run(S,h.body,{tap:[tx|0,ty|0]},ev); } }   // a touch on the screen, at tile x,y
  for(const h of H_("step")){ if(S.over||S.won) break; ev.fired.push(h.id); run(S,h.body,{},ev); }
  S.steps++;
  for(const h of H_("every")){ const n=Math.max(1,h.n|0); if(!S.over&&!S.won&&S.steps%(n*RATE)===0){ ev.fired.push(h.id); run(S,h.body,{},ev); } }
  // touches: a sprite's tile on another sprite's tile (or on any tail tile, as kind "tail"); each pair once a step, in id order
  const tw=H_("touch"); if(tw.length){ const snap=S.sprites.slice();
    for(const a of snap) for(const b of snap){ if(S.over||S.won) break; if(!S.sprites.includes(a)) continue;
      const kinds=[]; if(a!==b && at(b,a.x,a.y) && S.sprites.includes(b)) kinds.push([b.kind,b]); if(onTrail(b,a.x,a.y)) kinds.push(["tail",b]);
      for(const [k,o] of kinds) for(const h of tw) if(h.a===a.kind && h.b===k){ ev.fired.push(h.id); ev.touch=(ev.touch||[]); ev.touch.push(a.kind+">"+k); run(S,h.body,{self:a,other:o},ev); } } }
  return ev;
}
// the state as text, all in plain ASCII (the screen hashes bytes, the platform characters): variables by their number in names
function stateKey(S,names){ return `${S.steps}|${S.score}|${S.lives}|sp${S.speed}|${S.over?1:0}${S.won?1:0}|${S.bg}|${(names||Object.keys(S.vars).sort()).map(k=>S.vars[k]|0).join(",")}|`+S.sprites.map(s=>`${s.id}${s.kind[0]}${s.x},${s.y}${s.dir[0]}${s.tail}:${s.trail.map(t=>t.join(",")).join(";")}`).join("/"); }
root.WorldEngine={W,H,RATE,DIRS,OPP,KINDS,xorshift,newWorld,step,val,run,stateKey};
})(typeof window!=="undefined"?window:globalThis);
