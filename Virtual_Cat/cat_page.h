#pragma once
const char CAT_PAGE[] PROGMEM = R"CATPAGE(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Miso · your little house cat</title>
<style>
*{box-sizing:border-box}body{margin:0;background:#182524;color:#f6f4e9;font:16px/1.5 Inter,"Segoe UI",sans-serif}
main{max-width:1120px;margin:auto;padding:34px 28px 24px}header{display:flex;align-items:baseline;justify-content:space-between;gap:20px;margin-bottom:22px}
h1{font-size:34px;letter-spacing:-1px;font-weight:600;margin:0}header p{margin:0;color:#b4c5bb;font-size:14px}
.room{position:relative;overflow:hidden;border:1px solid #53695b;background:#bed3ca;aspect-ratio:16/9}
canvas{width:100%;height:100%;display:block}.caption{position:absolute;left:24px;top:18px;color:#263d34;font-size:18px;font-weight:600;margin:0}
footer{display:grid;grid-template-columns:1fr 1fr;gap:36px;margin-top:22px}article{border-top:1px solid #62786b;padding-top:14px}
h2{font-weight:500;font-size:18px;margin:0 0 4px}article p{margin:0;color:#b4c5bb;font-size:14px}
.count{float:right;color:#f5c788;font-size:20px}.connection{font-size:14px;color:#b4c5bb;margin:20px 0 0}
@media(max-width:600px){main{padding:22px 16px}header{align-items:start}h1{font-size:28px}header p{max-width:140px;text-align:right}.room{aspect-ratio:1/1}canvas{object-fit:cover}.caption{left:14px;top:12px;font-size:16px}footer{gap:20px}h2{font-size:16px}}
</style>
</head>
<body><main>
<header><h1>Miso</h1><p>Your little house cat</p></header>
<div class="room"><p class="caption" id="caption" aria-live="polite">A quiet afternoon.</p><canvas id="cat" width="960" height="540" role="img" aria-label="Animated orange cat sitting in a sunny room"></canvas></div>
<footer>
<article><span class="count" id="pets">0</span><h2>A little affection</h2><p>Hover your hand over the IR sensor to pet Miso.</p></article>
<article><span class="count" id="feeds">0</span><h2>Something to eat</h2><p>Press the button on P25 to fill the bowl.</p></article>
</footer><p class="connection" id="connection" role="status">Connecting to your ESP32…</p>
</main>
<script>
const canvas=document.querySelector('#cat'),ctx=canvas.getContext('2d');
const caption=document.querySelector('#caption'),connection=document.querySelector('#connection');
let previous=null,petUntil=0,feedUntil=0,particles=[],lastPoll=0,stopped=false;
const reduced=matchMedia('(prefers-reduced-motion: reduce)').matches;
function ellipse(x,y,rx,ry,color){ctx.fillStyle=color;ctx.beginPath();ctx.ellipse(x,y,rx,ry,0,0,Math.PI*2);ctx.fill()}
function path(points,color){ctx.fillStyle=color;ctx.beginPath();ctx.moveTo(...points[0]);for(const p of points.slice(1))ctx.lineTo(...p);ctx.closePath();ctx.fill()}
function stroke(points,color,width){ctx.strokeStyle=color;ctx.lineWidth=width;ctx.lineCap='round';ctx.beginPath();ctx.moveTo(...points[0]);for(const p of points.slice(1))ctx.lineTo(...p);ctx.stroke()}
function heart(x,y,s){ctx.save();ctx.translate(x,y);ctx.scale(s,s);ctx.fillStyle='#b45345';ctx.beginPath();ctx.moveTo(0,6);ctx.bezierCurveTo(-18,-5,-8,-18,0,-8);ctx.bezierCurveTo(8,-18,18,-5,0,6);ctx.fill();ctx.restore()}
function draw(time){
 const t=reduced?0:time/1000,petted=time<petUntil,eating=time<feedUntil;
 ctx.clearRect(0,0,960,540);ctx.fillStyle='#c7d8cd';ctx.fillRect(0,0,960,540);
 // Window, light and garden.
 ctx.fillStyle='#648578';ctx.fillRect(88,73,230,245);ctx.fillStyle='#e5edda';ctx.fillRect(98,83,210,225);
 ellipse(254,126,30,30,'#f8dba0');
 path([[98,235],[163,174],[228,220],[308,163],[308,308],[98,308]],'#a2bca2');
 path([[98,265],[192,214],[265,259],[308,227],[308,308],[98,308]],'#799d87');
 ctx.fillStyle='#648578';ctx.fillRect(198,83,10,225);ctx.fillRect(98,196,210,9);ctx.fillRect(75,308,257,14);
 path([[220,322],[365,322],[750,430],[410,430]],'#d9dfc2');
 ctx.fillStyle='#79968a';ctx.fillRect(0,399,960,9);ctx.fillStyle='#97afa0';ctx.fillRect(0,408,960,132);
 // Plant and side table.
 ctx.fillStyle='#6f8979';ctx.fillRect(745,248,110,9);ctx.fillRect(755,257,7,151);ctx.fillRect(838,257,7,151);
 path([[767,201],[829,201],[819,247],[777,247]],'#b67858');
 stroke([[798,205],[800,143]],'#496e54',5);ellipse(780,159,24,10,'#557c5a');ellipse(819,174,26,10,'#668b62');
 ellipse(794,132,12,24,'#557c5a');ellipse(817,146,20,9,'#72996a');
 // Rug and cat shadow.
 ellipse(483,455,227,57,'#6c8a79');ellipse(483,455,206,43,'#b6c0a1');
 ctx.strokeStyle='#829678';ctx.lineWidth=2;ctx.beginPath();ctx.ellipse(483,455,190,34,0,0,Math.PI*2);ctx.stroke();
 ellipse(482,443,110,20,'#7d8e74');
 // Tail swishes behind the body.
 ctx.strokeStyle='#bd7040';ctx.lineWidth=32;ctx.lineCap='round';ctx.beginPath();ctx.moveTo(530,417);
 ctx.bezierCurveTo(658,450,652+Math.sin(t*1.8)*18,342,604+Math.sin(t*1.8)*17,366);ctx.stroke();
 ctx.strokeStyle='#7e4f32';ctx.lineWidth=10;ctx.beginPath();ctx.moveTo(610,389);ctx.lineTo(632,393);ctx.stroke();
 // Body and paws.
 const breath=Math.sin(t*2)*2;
 ellipse(477,369,82,83+breath,'#ce8950');ellipse(477,389,47,55,'#eed3a1');
 ellipse(434,435,31,15,'#d9985d');ellipse(520,435,31,15,'#d9985d');
 stroke([[429,429],[429,438]],'#a76438',2);stroke([[441,429],[441,438]],'#a76438',2);
 stroke([[515,429],[515,438]],'#a76438',2);stroke([[527,429],[527,438]],'#a76438',2);
 // Head tilts into a pet or dips toward the bowl.
 ctx.save();ctx.translate(477,eating?325:292+breath);ctx.rotate(petted?-.1+Math.sin(t*5)*.035:0);
 path([[-68,-24],[-70,-104],[-17,-65]],'#ce8950');path([[68,-24],[70,-104],[17,-65]],'#ce8950');
 path([[-58,-46],[-60,-84],[-32,-61]],'#d8a08a');path([[58,-46],[60,-84],[32,-61]],'#d8a08a');
 ellipse(0,-9,79,66,'#d9985d');
 path([[-21,-69],[-12,-42],[-4,-68]],'#9a5b35');path([[4,-68],[12,-42],[21,-69]],'#9a5b35');
 path([[-70,-30],[-45,-24],[-70,-17]],'#9a5b35');path([[70,-30],[45,-24],[70,-17]],'#9a5b35');
 ellipse(-23,16,28,20,'#f2d8ac');ellipse(23,16,28,20,'#f2d8ac');
 const blink=Math.sin(t*.7)> .992;
 if(petted||eating||blink){stroke([[-43,-9],[-29,-15],[-15,-9]],'#293b2f',4);stroke([[15,-9],[29,-15],[43,-9]],'#293b2f',4)}
 else{ellipse(-29,-12,12,15,'#eee5b7');ellipse(29,-12,12,15,'#eee5b7');ellipse(-29,-12,4,12,'#293b2f');ellipse(29,-12,4,12,'#293b2f')}
 path([[-8,11],[8,11],[0,19]],'#8f5246');stroke([[0,19],[0,25],[-8,29]],'#7d503a',2);stroke([[0,25],[8,29]],'#7d503a',2);
 stroke([[-39,17],[-92,8]],'#6d634c',2);stroke([[-40,25],[-94,28]],'#6d634c',2);
 stroke([[39,17],[92,8]],'#6d634c',2);stroke([[40,25],[94,28]],'#6d634c',2);
 ctx.restore();
 // Food bowl.
 ellipse(665,465,53,13,'#7d8e74');path([[617,440],[713,440],[699,470],[631,470]],'#c36950');ellipse(665,440,48,12,'#e49b77');
 ellipse(665,440,37,7,'#824d36');
 if(eating){for(let i=0;i<13;i++)ellipse(641+(i*17)%52,437+(i*7)%8,4,3,'#d1a36a')}
 if(eating){ctx.fillStyle='#334c3c';ctx.font='18px sans-serif';ctx.fillText('nom nom',601,396+Math.sin(t*5)*3)}
 particles=particles.filter(p=>time-p.born<2200);
 for(const p of particles){const age=(time-p.born)/2200;ctx.globalAlpha=1-age;heart(p.x+Math.sin(age*4)*8,p.y-age*90,.8);ctx.globalAlpha=1}
 if(petted&&reduced)heart(570,210,1);
 requestAnimationFrame(draw);
}
requestAnimationFrame(draw);
async function poll(){
 try{
  const response=await fetch('/api/state',{cache:'no-store'});
  if(!response.ok)throw Error('offline');
  const state=await response.json(),now=performance.now();
  if(previous && previous.boot===state.boot){
   if(state.pets>previous.pets){
    petUntil=now+3000;caption.textContent='That’s the spot. Prrrr.';
    if(!reduced)for(let i=0;i<5;i++)particles.push({x:410+i*34,y:210+(i%2)*18,born:now+i*80});
   }
   if(state.feeds>previous.feeds){feedUntil=now+3000;caption.textContent='Dinner is served. Thank you!'}
  }
  document.querySelector('#pets').textContent=state.pets;
  document.querySelector('#feeds').textContent=state.feeds;
  connection.textContent=state.detected?'Hand detected · move away, then hover to pet again.':'Connected to your ESP32 · Miso is waiting.';
  previous=state;lastPoll=now;
  if(now>petUntil&&now>feedUntil)caption.textContent='A quiet afternoon.';
 }catch{connection.textContent='ESP32 disconnected · reconnecting…'}
 if(!stopped)setTimeout(poll,300);
}
poll();
</script></body></html>
)CATPAGE";
