/* Kids Lab 2.0 · the game screen's drawings, the same as 1.0 and the screen (device/tools/make_art.py renders these for the device):
   4 worlds (backgrounds), an obstacle per world, foods, snake colors. Copied from platform/index.html; keep them the same. */
(function(root){
const W=20, H=11;
function xorshift(seed){ let x=seed>>>0||1; return ()=>{ x^=x<<13; x>>>=0; x^=x>>>17; x^=x<<5; x>>>=0; return x; }; }
const FOODS = {
  apple:'<path d="M16 10c-4-3-11-.5-11 7.5S10 29 13.5 29c1.4 0 1.9-.7 2.5-.7s1.1.7 2.5.7C22 29 27 25 27 17.5S20 7 16 10z" fill="#E0435B"/><path d="M16 10c0-3 1.5-5 4-6" stroke="#8B5A2B" stroke-width="2" fill="none" stroke-linecap="round"/><ellipse cx="21" cy="6.5" rx="3.5" ry="1.7" fill="#2F9E44" transform="rotate(-25 21 6.5)"/>',
  cherry:'<path d="M10 18C12 10 16 6 20 4M22 19c-1-6-1-10-2-15" stroke="#2F9E44" stroke-width="2" fill="none" stroke-linecap="round"/><circle cx="10" cy="22" r="6" fill="#E0435B"/><circle cx="22" cy="23" r="6" fill="#E0435B"/>',
  diamond:'<path d="M16 3l11 13-11 13L5 16z" fill="#12B5CB"/><path d="M16 3l4 13h-4z" fill="#FFFFFF" opacity=".6"/>'
};
const COLORS = {cyan:"#12B5CB",mint:"#2BC48A",orange:"#F2A33A",pink:"#FF5FA2"};
// 4 arenas: a background and a few simple obstacles. Obstacles never sit in the start row (row 5).
const ARENAS = {
  jungle:{he:"ג׳ונגל", a:"#1e4d2b", b:"#235a33", guide:"rgba(255,255,255,.08)", label:"#ffd84d",
    obs:[[3,2],[4,2],[9,3],[10,3],[15,2],[16,2],[1,8],[2,8],[7,8],[12,9],[17,8],[18,8]]},
  desert:{he:"מקדש במדבר", a:"#e2b56c", b:"#d9aa5f", guide:"rgba(70,40,0,.08)", label:"#3a2410",
    obs:[[3,1],[8,1],[13,1],[18,1],[6,3],[14,3],[6,7],[14,7],[3,9],[8,9],[13,9],[18,9]]},
  neon:{he:"עיר ניאון", a:"#110e2b", b:"#141036", guide:"rgba(18,181,203,.12)", label:"#ffd84d",
    obs:[[5,1],[6,1],[13,1],[14,1],[1,3],[18,3],[18,4],[1,7],[5,9],[6,9],[13,9],[14,9]]},
  space:{he:"חלל", a:"#0b0a1f", b:"#0e0c26", guide:"rgba(255,255,255,.07)", label:"#ffd84d",
    obs:[[2,2],[9,1],[6,3],[16,2],[13,4],[10,7],[17,7],[1,8],[7,8],[4,7],[11,10],[19,9]]}
};
function obstacleSVG(k,x,y){
  if(k==="jungle") return `<ellipse cx="${x+5.7}" cy="${y+6.6}" rx="4" ry="3.1" fill="rgba(0,0,0,.28)"/><circle cx="${x+5}" cy="${y+5}" r="4.2" fill="#2f9e44"/><circle cx="${x+3.6}" cy="${y+4}" r="2.2" fill="#3fb556"/><circle cx="${x+6.4}" cy="${y+4.3}" r="2" fill="#38a84d"/><circle cx="${x+5}" cy="${y+6.5}" r="2.1" fill="#2a8f3d"/><circle cx="${x+3.3}" cy="${y+3.3}" r="1" fill="#9fe8a8" opacity=".85"/>`;
  // desert: a sandstone temple pillar, a strong dark outline so it reads on the sand
  if(k==="desert") return `<ellipse cx="${x+5.8}" cy="${y+9.3}" rx="4.6" ry="1" fill="rgba(80,45,10,.35)"/><rect x="${x+1.2}" y="${y+7.8}" width="7.6" height="1.7" rx=".4" fill="#a8743a" stroke="#6e4418" stroke-width=".4"/><rect x="${x+2.3}" y="${y+2.4}" width="5.4" height="5.5" fill="#f6e6c2" stroke="#6e4418" stroke-width=".45"/><path d="M${x+3.6} ${y+2.8}v4.8M${x+5} ${y+2.8}v4.8M${x+6.4} ${y+2.8}v4.8" stroke="#c99a58" stroke-width=".55"/><rect x="${x+1.3}" y="${y+.8}" width="7.4" height="1.8" rx=".4" fill="#e2c38a" stroke="#6e4418" stroke-width=".45"/>`;
  // neon city: a glowing neon block with a bright core
  if(k==="neon") return `<rect x="${x+.4}" y="${y+.4}" width="9.2" height="9.2" rx="2" fill="#ff5fa2" opacity=".18"/><rect x="${x+1.2}" y="${y+1.2}" width="7.6" height="7.6" rx="1.4" fill="#2a2560" stroke="#12b5cb" stroke-width="1.1"/><path d="M${x+5} ${y+2.8}l2.2 2.2-2.2 2.2-2.2-2.2z" fill="#ff5fa2"/><circle cx="${x+5}" cy="${y+5}" r=".8" fill="#fff"/>`;
  const rr=[4.5,3.8,4.6,4,4.4,3.6,4.5,3.9], pts=rr.map((r,i)=>{ const t=i*Math.PI/4+.3; return (x+5+r*Math.cos(t)).toFixed(2)+","+(y+5+r*Math.sin(t)).toFixed(2); }).join(" ");
  return `<polygon points="${pts}" fill="#7a8399" stroke="#2f3646" stroke-width=".6"/><circle cx="${x+4}" cy="${y+4.3}" r="1.05" fill="#535b6e"/><circle cx="${x+6.4}" cy="${y+6}" r=".7" fill="#535b6e"/><path d="M${x+2.6} ${y+3.4}q1.2-1.6 3.2-1.4" stroke="#a3acc0" stroke-width=".5" fill="none" stroke-linecap="round"/>`;
}
const arenaCache={};
function arenaSVG(k){
  if(arenaCache[k]) return arenaCache[k];
  const A_=ARENAS[k]; let s=`<rect width="${W*10}" height="${H*10}" fill="${A_.a}"/>`;
  for(let y=0;y<H;y++) for(let x=0;x<W;x++) if((x+y)%2) s+=`<rect x="${x*10}" y="${y*10}" width="10" height="10" fill="${A_.b}"/>`;
  const rnd=xorshift(k.length*97+13), cells=n=>Array.from({length:n},()=>[rnd()%W,rnd()%H]).filter(([x,y])=>!A_.obs.some(o=>o[0]===x&&o[1]===y));
  if(k==="jungle"){ for(const [x,y] of cells(24)) s+=`<path d="M${x*10+3} ${y*10+7}l1-3 1 3 1-4 1 4" stroke="#3d8f4f" stroke-width=".6" fill="none" stroke-linejoin="round"/>`;
    for(const [x,y] of cells(9)) s+=`<circle cx="${x*10+5}" cy="${y*10+5}" r=".7" fill="${rnd()%2?"#ffd84d":"#ff5fa2"}" opacity=".8"/>`; }
  if(k==="desert"){ for(const [x,y] of cells(20)) s+=`<path d="M${x*10+1} ${y*10+6}q4-2.6 8 0" stroke="#c48f48" stroke-width=".7" fill="none" opacity=".7"/>`;
    for(const [x,y] of cells(10)) s+=`<circle cx="${x*10+3+rnd()%5}" cy="${y*10+3+rnd()%5}" r=".55" fill="#b98a4e" opacity=".7"/>`; }
  if(k==="neon"){ for(let i=0;i<=W;i++) s+=`<path d="M${i*10} 0v${H*10}" stroke="${i%4?"#ff5fa2":"#12b5cb"}" stroke-width="${i%4?.25:.4}" opacity="${i%4?.22:.45}"/>`;
    for(let j=0;j<=H;j++) s+=`<path d="M0 ${j*10}h${W*10}" stroke="${j%4?"#ff5fa2":"#12b5cb"}" stroke-width="${j%4?.25:.4}" opacity="${j%4?.22:.45}"/>`; }
  if(k==="space"){ s+=`<circle cx="18" cy="22" r="24" fill="#ff5fa2" opacity=".06"/><circle cx="170" cy="80" r="28" fill="#6a4cff" opacity=".08"/>`;
    for(let i=0;i<76;i++) s+=`<circle cx="${rnd()%(W*100)/10}" cy="${rnd()%(H*100)/10}" r="${(2+rnd()%5)/10}" fill="#fff" opacity="${(3+rnd()%7)/10}"/>`;
    s+=`<circle cx="113" cy="93" r="11" fill="#6a4cff" opacity=".55"/><ellipse cx="113" cy="93" rx="17" ry="4" fill="none" stroke="#ff5fa2" stroke-width=".8" opacity=".55"/>`; }
  return arenaCache[k]=s;
}
const obstaclesSVG=(k,obs,cls="")=>`<g class="${cls}">${obs.map(([x,y])=>obstacleSVG(k,x*10,y*10)).join("")}</g>`;
root.KLArt={FOODS,COLORS,ARENAS,obstacleSVG,arenaSVG,obstaclesSVG};
})(typeof window!=="undefined"?window:globalThis);
