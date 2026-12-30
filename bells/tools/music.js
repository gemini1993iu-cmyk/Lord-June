'use strict';
const $=id=>document.getElementById(id), json=id=>JSON.parse($(id).textContent);
const info=json('patch'), scenes=json('catalog'), pictures=json('pictures');
const width=49, limit=1024**3, rate=24000;
const audio=$('player'), library=$('library'), filter=$('filter'), search=$('search');
const itemById=new Map(scenes.map(s=>[s.id,s])), assigned=new Map();
let db=null, current=scenes[0], previewURL, busy=false, page=0, fallbackPersonal=false;
const mixPlayer=$('mixPlayer');
let songs=[],fadeSeconds=4,selected=0,playlistMode=false,mixURL,serial=0;
const pretty=bytes=>(bytes/1048576).toFixed(1)+' MB';
function report(message='',error=false){
 $('report').textContent=message;
 $('report').classList.toggle('error',error);
}
function lock(state){
 busy=state;
 for(const id of ['get','export','pick','replace','remove','base','addSongs','crossfade','mixAction'])$(id).disabled=state;
}
function showPage(){
 let studio=location.hash!=='#game'&&(location.hash==='#music'||/\/music\/?$/.test(location.pathname));
 $('game').hidden=studio;$('studio').hidden=$('editor').hidden=!studio;
 $('gameTab').classList.toggle('active',!studio);$('musicTab').classList.toggle('active',studio);
 showModes();
 if(!busy)report();
}
function view(i){
 page=(i+pictures.length)%pictures.length;
 const [text,src]=pictures[page];
 $('shot').src=src;$('shot').alt=$('caption').textContent=text;
 [...$('gallery').children].forEach((el,k)=>el.setAttribute('aria-pressed',k===page));
}
pictures.forEach(([text,src],i)=>{
 const el=document.createElement('button'),im=new Image();
 im.alt=text;im.src=src;el.append(im);el.onclick=()=>view(i);$('gallery').append(el);
});
$('back').onclick=()=>view(page-1);$('forward').onclick=()=>view(page+1);
onhashchange=showPage;showPage();view(0);
function stored(method,key,value){
 return new Promise((resolve,reject)=>{
  const tx=db.transaction('tracks',method==='getAll'?'readonly':'readwrite');
  const table=tx.objectStore('tracks');
  const req=method==='getAll'?table.getAll():method==='delete'?table.delete(key):table.put(value);
  tx.oncomplete=()=>resolve(req.result);
  tx.onabort=()=>reject(tx.error||Error('Storage unavailable'));
 });
}
function temporary(){
 db=null;
 $('privacy').textContent='Browser storage unavailable. Download before closing this tab to keep your music.';
}
async function restore(){
 try{
  db=await new Promise((resolve,reject)=>{
   const request=indexedDB.open('Melior-Music-1',1);
   request.onupgradeneeded=()=>request.result.createObjectStore('tracks',{keyPath:'id'});
   request.onsuccess=()=>resolve(request.result);
   request.onerror=request.onblocked=()=>reject(Error('Storage unavailable'));
  });
  for(const entry of await stored('getAll')){
   if(itemById.has(entry.id)&&presentTrack(entry))assigned.set(entry.id,entry);
   if(entry.id==='queue'&&Array.isArray(entry.songs)&&entry.songs.length<=128){
    songs=entry.songs.filter(t=>presentTrack(t)&&t.pcm.size>=16);
    if([1,2,4,6,8].includes(entry.seconds))fadeSeconds=entry.seconds;
   }
  }
 }catch{temporary()}
}
const total=()=>[...assigned.values(),...songs].reduce((n,t)=>n+t.pcm.size,info.size+width*4+8+(songs.length?8+4*songs.length:0));
function displayCount(){
 const n=assigned.size+songs.length;
 $('count').textContent=n===1?'1 track added':n+' tracks added';
 $('size').textContent='Windows x64 · '+pretty(n?total():info.size);
}
function matches(){
 const q=search.value.trim().toLowerCase();
 return scenes.filter(s=>(!filter.value||(filter.value==='custom'?assigned.has(s.id):filter.value===s.group))&&
  (s.name+' '+s.group+' '+(assigned.get(s.id)?.name||'')).toLowerCase().includes(q));
}
function list(){
 const shown=matches(),y=library.scrollTop;library.replaceChildren();
 if(!shown.length){
  const el=document.createElement('p');el.style.padding='16px';el.textContent=filter.value==='custom'&&!assigned.size?'Add a track to see it here.':'No scenes found.';library.append(el);
 }
 let group;
 for(const s of shown){
  if(group!==s.group){
   group=s.group;const section=document.createElement('div');
   section.className='group label';section.textContent=group;library.append(section);
  }
  const el=document.createElement('button'),t=assigned.get(s.id);
  el.id='cue'+s.id;el.className='scene'+(t?' custom':'');
  el.setAttribute('aria-current',s===current);
  el.innerHTML='<img alt=""><span></span>'+(t?'<svg><use href="#tune"/></svg>':'');
  el.firstChild.src=s.photo;
  const small=document.createElement('small');small.textContent=t?t.name:songs.length?'Playlist':'Original';
  el.children[1].append(s.name,small);
  el.onclick=()=>choose(s);library.append(el);
 }
 library.scrollTop=y;
}
function choose(s,scroll=false){
 current=s;
 for(const el of library.querySelectorAll('button'))el.setAttribute('aria-current',el.id==='cue'+s.id);
 const node=$('cue'+s.id);
 if(scroll&&node)library.scrollTop+=node.getBoundingClientRect().top-library.getBoundingClientRect().top-46;
 $('region').textContent=s.group;$('sceneTitle').textContent=s.name;
 $('preview').src=s.photo;$('preview').alt=s.name+' in the game';
 $('preview').parentElement.style.setProperty('--photo','url('+s.photo+')');
 $('desc').textContent=s.description;
 $('pickLabel').textContent=s.id===41?'Add opening track':'Add track';
 const t=assigned.get(s.id);
 $('pick').hidden=$('original').hidden=!!t;$('userTrack').hidden=!t;
 audio.pause();audio.removeAttribute('src');audio.load();
 if(previewURL)URL.revokeObjectURL(previewURL);
 if(t){
  $('trackName').textContent=t.name;$('trackName').title=t.name;
  previewURL=wav(t.pcm);audio.src=previewURL;

 }
}
function step(dir){
 let set=matches();
 if(!set.length)set=scenes;
 let i=set.indexOf(current);
 choose(set[i<0?(dir>0?0:set.length-1):(i+dir+set.length)%set.length],true);
}
function refine(){
 list();let set=matches();if(set.length&&!set.includes(current))choose(set[0]);library.scrollTop=0;
}
for(const group of new Set(scenes.map(s=>s.group)))filter.add(new Option(group,group));
filter.onchange=search.oninput=refine;
$('previous').onclick=()=>step(-1);$('nextScene').onclick=()=>step(1);
document.addEventListener('keydown',e=>{
 if(!['ArrowLeft','ArrowRight'].includes(e.key)||['INPUT','SELECT','AUDIO'].includes(e.target.tagName))return;
 const d=e.key==='ArrowLeft'?-1:1;
 if(!$('game').hidden)view(page+d);else if(!playlistMode)step(d);
});
async function convert(file,id,added=0){
 if(!file.size||file.size>120*1024*1024)throw Error('Choose a nonempty audio file up to 120 MB.');
 let buffer;
 try{
  const ctx=new OfflineAudioContext(2,1,rate);
  buffer=await ctx.decodeAudioData(await file.arrayBuffer());
 }catch{throw Error('This audio could not be read. Try an MP3 or WAV file.')}
 if(!buffer.length||buffer.length>rate*600)throw Error('Choose a track up to ten minutes long.');
 if(total()+added-(assigned.get(id)?.pcm.size||0)+buffer.length*4>limit)throw Error('This would exceed 1 GB. Try a shorter file.');
 if(buffer.numberOfChannels>2){
  const mix=new OfflineAudioContext(2,buffer.length,rate),source=mix.createBufferSource();
  source.buffer=buffer;source.connect(mix.destination);source.start();buffer=await mix.startRendering();
 }
 const left=buffer.getChannelData(0),right=buffer.numberOfChannels===1?left:buffer.getChannelData(1);
 // Playlist only. Trim digital padding and gently level tracks. The peak cap
 // leaves room for two overlapping stereo signals at equal power.
 let begin=0,end=buffer.length,gain=1;
 if(id===null){
  const quiet=i=>Math.max(Math.abs(left[i]),Math.abs(right[i]))<.0001;
  while(begin<end&&quiet(begin))begin++;
  while(end>begin&&quiet(end-1))end--;
  if(end-begin<4)throw Error('No audible music found.');
  let energy=0,peak=0;
  for(let i=begin;i<end;i++){
   energy+=left[i]*left[i]+right[i]*right[i];
   peak=Math.max(peak,Math.abs(left[i]),Math.abs(right[i]));
  }
  gain=Math.min(.70/peak,2,.125/Math.sqrt(energy/(2*(end-begin))));
 }
 const pcm=new ArrayBuffer((end-begin)*4),out=new DataView(pcm);
 for(let i=begin;i<end;i++){
  out.setInt16(4*(i-begin),Math.round(Math.max(-1,Math.min(1,left[i]*gain))*32767),true);
  out.setInt16(4*(i-begin)+2,Math.round(Math.max(-1,Math.min(1,right[i]*gain))*32767),true);
 }
 return new Blob([pcm]);
}
async function change(file,remove=false){
 if(busy||(!file&&!remove))return;
 const s=current;
 lock(true);report(remove?'Restoring original music…':'Preparing music for '+s.name+'…');
 try{
  let t;
  if(!remove)t={id:s.id,name:file.name,pcm:await convert(file,s.id)};
  if(db){
   try{await stored(remove?'delete':'put',s.id,t)}
   catch{throw Error('This browser has no space for the change. Free some storage and try again.')}
  }
  if(remove)assigned.delete(s.id);else assigned.set(s.id,t);
  list();choose(current);displayCount();
  report(remove?(songs.length?'Playlist restored for ':'Original audio restored for ')+s.name+'.':'Added to '+s.name+'. Preview below or choose another scene.');
 }catch(err){report(err.message,true)}
 finally{lock(false)}
}
$('pick').onclick=$('replace').onclick=()=>$('file').click();
$('remove').onclick=()=>change(null,true);
$('file').onchange=e=>{const f=e.target.files[0];e.target.value='';change(f)};
const drop=$('drop');
for(const event of ['dragover','drop'])window.addEventListener(event,e=>e.preventDefault());
drop.ondragover=()=>drop.classList.add('drag');
drop.ondragleave=()=>drop.classList.remove('drag');
drop.ondrop=e=>{
 drop.classList.remove('drag');
 if(e.dataTransfer.files.length!==1)report('Choose one track for this scene.',true);
 else change(e.dataTransfer.files[0]);
};
async function checked(bytes,hash,size){
 if(bytes.length!==size)throw Error('The game file is incomplete.');
 const digest=await crypto.subtle.digest('SHA-256',bytes);
 const hex=Array.from(new Uint8Array(digest),x=>x.toString(16).padStart(2,'0')).join('');
 if(hex!==hash)throw Error('The game checksum does not match.');
 return bytes;
}
// Avoid an intermediate JS array of nearly 100 million single-character
// strings on each offline export. Older browsers get a bounded scratch buffer.
function decode(s){
 if(typeof Uint8Array.fromBase64==='function')return Uint8Array.fromBase64(s);
 const pad=s.endsWith('==')?2:s.endsWith('=')?1:0;
 const result=new Uint8Array(s.length/4*3-pad);
 let pos=0;
 for(let i=0;i<s.length;i+=262144){
  const block=atob(s.slice(i,i+262144));
  for(let j=0;j<block.length;j++)result[pos++]=block.charCodeAt(j);
 }
 return result;
}
// Keep a temporary GitHub/CDN outage from discarding all completed parts.
async function fetchPart(url){
 for(let attempt=0;attempt<3;attempt++){
  try{
   const r=await fetch(url,{signal:AbortSignal.timeout(90000)});
   if(r.ok||attempt===2||r.status<500&&r.status!==429)return r;
  }catch(e){if(attempt===2)throw e}
  await new Promise(done=>setTimeout(done,600*(attempt+1)));
 }
}
async function stock(file){
 if(!window.crypto?.subtle)throw Error('Open in a current version of Edge or Chrome on your PC.');
 if(!file&&$('offline').textContent.length)return checked(decode($('offline').textContent),info.sha256,info.size);
 if(!file&&location.protocol!=='file:'){
  try{
   const res=await fetch('/download/'+info.file);
   if(res.ok)return await checked(new Uint8Array(await res.arrayBuffer()),info.sha256,info.size);
  }catch{ /* The small launcher can also retrieve the immutable shared parts. */ }
 }
 if(file&&file.size===info.size)
  return checked(new Uint8Array(await file.arrayBuffer()),info.sha256,info.size);
 let old=new Uint8Array(info.base.bytes);
 if(file){
  if(file.size!==old.length)throw Error('Use the original 5.6.0 Windows game.');
  old.set(new Uint8Array(await file.arrayBuffer()));
 }else{
  let pos=0;
  for(const part of info.base.parts){
   report('Downloading verified game data… '+Math.floor(pos*100/old.length)+'%');
   const res=await fetchPart(info.url+part.file);
   if(!res.ok)throw Error('Could not load the shared game files.');
   old.set(await checked(new Uint8Array(await res.arrayBuffer()),part.sha256,part.bytes),pos);pos+=part.bytes;
  }
 }
 await checked(old,info.base.sha256,info.base.bytes);
 const blocks=[];
 const updates=info.updates||(info.supplemental?[info.supplemental]:[]);
 for(const [which,part] of updates.entries()){
  const local=Array.from($('base').files).find(f=>f.name===part.file&&f.size===part.bytes);
  report('Checking the artwork… '+(which+1)+' / '+updates.length);
  const source=local||await fetchPart(part.url);
  if(!local&&!source.ok)throw Error('The 6.3.3 game data is unavailable.');
  blocks.push(await checked(new Uint8Array(await source.arrayBuffer()),part.sha256,part.bytes));
 }
 blocks.push(decode(info.data));
 const bytes=new Uint8Array(await new Response(new Blob(blocks).stream().pipeThrough(new DecompressionStream('gzip'))).arrayBuffer());
 const game=new Uint8Array(info.size);
 let at=0,extra=0;
 for(const [i,n] of info.runs){
  game.set(i<0?bytes.subarray(extra,extra+n):old.subarray(i,i+n),at);
  at+=n;if(i<0)extra+=n;
 }
 return checked(game,info.sha256,info.size);
}
async function download(personal,file){
 if(busy)return;
 lock(true);audio.pause();mixPlayer.pause();report('Preparing the Windows game…');$('fallback').hidden=true;
 try{
  const parts=[await stock(file)];
  let filename=info.file;
  if(personal&&(assigned.size||songs.length)){
   const lengths=new DataView(new ArrayBuffer((width+songs.length)*4));
   for(let i=0;i<width;i++){
    const track=assigned.get(i);if(!track)continue;
    lengths.setUint32(i*4,track.pcm.size,true);parts.push(track.pcm);
   }
   if(songs.length){
    songs.forEach((song,i)=>{
     lengths.setUint32(4*(width+i),song.pcm.size,true);parts.push(song.pcm);
    });
    const mix=new DataView(new ArrayBuffer(8));
    mix.setUint32(0,songs.length,true);mix.setUint32(4,fadeSeconds*rate,true);
    parts.push(lengths,mix,'BELLPCM2');
   }else parts.push(lengths,'BELLPCM1');
   filename=filename.replace('.exe','-My-Music.exe');
  }
  const blob=new Blob(parts,{type:'application/octet-stream'});
  if(blob.size>limit)throw Error('The download exceeds 1 GB.');
  const url=URL.createObjectURL(blob),a=document.createElement('a');
  a.href=url;a.download=filename;document.body.append(a);a.click();a.remove();setTimeout(()=>URL.revokeObjectURL(url),90000);
  report('Download ready. Look for '+filename+' in your downloads.');
 }catch(err){
  report('No game was saved. '+err.message,true);fallbackPersonal=personal;$('fallback').hidden=false;
 }finally{lock(false)}
}
$('base').onchange=async e=>{
 const f=Array.from(e.target.files).find(f=>f.size===info.size||f.size===info.base.bytes);
 if(f)await download(fallbackPersonal,f);
 else report('Select the original game executable.',true);
 e.target.value='';
};
$('export').onclick=()=>download(true);$('get').onclick=()=>download(false);
// Playlist edits are one IndexedDB transaction, including the current order.
// The string key can't collide with the 49 numeric scene IDs from 5.8.0.
function presentTrack(t){
 return t&&typeof t.name==='string'&&t.pcm instanceof Blob&&t.pcm.size>0&&
   t.pcm.size<=600*rate*4&&t.pcm.size%4===0;
}
function wav(pcm){
 const h=new ArrayBuffer(44),v=new DataView(h);
 function ascii(i,str){for(const c of str)v.setUint8(i++,c.charCodeAt(0))}
 ascii(0,'RIFF');v.setUint32(4,36+pcm.size,true);ascii(8,'WAVEfmt ');
 [16,131073,rate,rate*4,1048580].forEach((x,i)=>v.setUint32(16+i*4,x,true));
 ascii(36,'data');v.setUint32(40,pcm.size,true);
 return URL.createObjectURL(new Blob([h,pcm],{type:'audio/wav'}));
}
function duration(t){
 const seconds=Math.round(t.pcm.size/4/rate);
 return Math.floor(seconds/60)+':'+String(seconds%60).padStart(2,'0');
}
function overlap(a,b){
 return Math.min(fadeSeconds*rate,Math.floor(Math.min(a.pcm.size,b.pcm.size)/16));
}
function showModes(){
 $('editor').hidden=playlistMode||$('studio').hidden;
 $('queue').hidden=!playlistMode||$('studio').hidden;
 $('queueMode').setAttribute('aria-pressed',playlistMode);
 $('sceneMode').setAttribute('aria-pressed',!playlistMode);
 if($('editor').hidden)audio.pause();
 if($('queue').hidden)mixPlayer.pause();
}
function mode(queue){
 playlistMode=queue;
 if(!busy)report();
 showModes();
}
function loadMix(pcm,text,play){
 if(mixURL)URL.revokeObjectURL(mixURL);
 mixPlayer.pause();
 mixPlayer.src=mixURL=wav(pcm);
 $('mixLabel').textContent=text;
 if(play)mixPlayer.play().catch(()=>{});
}
function selectSong(index,play=false){
 serial++;
 selected=index;
 [...$('songs').children].forEach((li,i)=>li.classList.toggle('playing',i===index));
 if(!songs.length)return;
 const a=songs[index],b=songs[(index+1)%songs.length];
 $('mixAction').textContent=songs.length===1?'Preview loop':'Preview transition';
 $('mixHelp').textContent=(songs.length===1?'This song loops back into itself. ':'Next up · '+b.name+' · ')+
    (overlap(a,b)/rate).toFixed(1)+' s overlap. Short tracks use a shorter blend.';
 loadMix(a.pcm,a.name,play);
}
async function previewJoin(){
 if(!songs.length||busy)return;
 const a=songs[selected],b=songs[(selected+1)%songs.length],request=++serial;
 const n=overlap(a,b),pre=Math.min(rate*2,a.pcm.size/4-n),post=Math.min(rate*2,b.pcm.size/4-n);
 try{
  // Read only the edges. Use the same sample-centred cosine/sine law as the game.
  const x=new Int16Array(await a.pcm.slice(-4*(pre+n)).arrayBuffer());
  const y=new Int16Array(await b.pcm.slice(0,4*(n+post)).arrayBuffer());
  if(request!==serial||$('queue').hidden)return;
  const out=new Int16Array(2*(pre+n+post));
  out.set(x.subarray(0,2*pre));out.set(y.subarray(2*n),2*(pre+n));
  for(let i=0;i<n;i++){
   const angle=Math.PI*.5*(i+.5)/n;
   for(let ch=0;ch<2;ch++){
    const k=2*(pre+i)+ch;
    out[k]=Math.round(x[k]*Math.cos(angle)+y[2*i+ch]*Math.sin(angle));
   }
  }
  loadMix(new Blob([out]),a.name+' → '+b.name,true);
 }catch{report('The transition could not be previewed. Try adding the track again.',true)}
}
function renderQueue(){
 const container=$('songs'),top=container.scrollTop;
 container.replaceChildren();
 $('queueCount').textContent=songs.length;
 $('queueDrop').hidden=$('emptyHelp').hidden=!!songs.length;
 $('mixControls').hidden=!songs.length;
 $('crossfade').value=String(fadeSeconds);
 $('priority').textContent=songs.length?'Auto mix · '+fadeSeconds+' s crossfade':'Scene music takes priority';
 songs.forEach((t,i)=>{
  const li=document.createElement('li'),listen=document.createElement('button');
  listen.className='listen';listen.title=t.name;
  listen.innerHTML='<b></b><span class="file"></span>';
  listen.firstChild.textContent=String(i+1).padStart(2,'0');
  const length=document.createElement('small');
  length.textContent=duration(t);listen.lastChild.append(t.name,length);
  listen.onclick=()=>selectSong(i,true);
  li.append(listen);
  function action(title,path,disabled,run){
   const el=document.createElement('button');
   el.title=title;el.setAttribute('aria-label',title+' '+t.name);
   el.innerHTML='<svg viewBox="0 0 24 24"><path d="'+path+'"/></svg>';
   el.disabled=disabled;el.onclick=run;li.append(el);
  }
  action('Move up','m5 15 7-7 7 7',i===0,()=>moveSong(i,i-1));
  action('Move down','m5 9 7 7 7-7',i===songs.length-1,()=>moveSong(i,i+1));
  action('Remove','M6 6l12 12M6 18 18 6',false,()=>moveSong(i,-1));
  container.append(li);
 });
 container.scrollTop=top;
 if(!songs.length){
  serial++;mixPlayer.pause();mixPlayer.removeAttribute('src');mixPlayer.load();
  if(mixURL)URL.revokeObjectURL(mixURL);
  $('mixHelp').textContent='Songs overlap as one fades out and the next fades in. Short tracks use a shorter overlap.';
 }else selectSong(selected);
}
async function saveQueue(next,focus,seconds=fadeSeconds){
 if(db){
  try{await stored('put','queue',{id:'queue',songs:next,seconds})}
  catch{throw Error('The browser could not save the playlist. Check available storage.')}
 }
 songs=next;fadeSeconds=seconds;selected=Math.max(0,Math.min(focus,songs.length-1));
 renderQueue();displayCount();list();
}
async function editQueue(fn){
 if(busy)return;
 lock(true);report();
 try{await fn()}catch(e){$('crossfade').value=String(fadeSeconds);report(e.message,true)}
 finally{lock(false)}
}
function moveSong(i,to){
 return editQueue(async()=>{
  const next=songs.slice(),[song]=next.splice(i,1);
  if(to>=0)next.splice(to,0,song);
  await saveQueue(next,to>=0?to:Math.max(0,next.indexOf(songs[selected])));
  if(to>=0)$('songs').children[to].scrollIntoView({block:'nearest'});
 });
}
function addSongs(files){
 if(!files.length)return;
 return editQueue(async()=>{
  if(songs.length+files.length>128)throw Error('The playlist can hold up to 128 songs.');
  const next=songs.slice();let added=songs.length?0:8;
  for(const [i,file] of files.entries()){
   report('Preparing '+(i+1)+' of '+files.length+' · '+file.name);
   try{
    const pcm=await convert(file,null,added+4);
    next.push({name:file.name,pcm});added+=4+pcm.size;
   }catch(e){throw Error(file.name+' — '+e.message+' Playlist unchanged.')}
  }
  const first=songs.length;
  await saveQueue(next,first);
  $('songs').children[first].scrollIntoView({block:'nearest'});
  report(files.length===1?'Song added to the playlist.':files.length+' songs added to the playlist.');
 });
}
$('queueMode').onclick=()=>mode(true);
$('sceneMode').onclick=()=>mode(false);
$('mixAction').onclick=previewJoin;
$('crossfade').onchange=e=>editQueue(()=>saveQueue(songs,selected,Number(e.target.value)));
$('addSongs').onclick=()=>$('songFiles').click();
$('songFiles').onchange=e=>{const files=Array.from(e.target.files);e.target.value='';addSongs(files)};
$('queueArea').ondragover=()=>$('queueArea').classList.add('drag');
$('queueArea').ondragleave=()=>$('queueArea').classList.remove('drag');
$('queueArea').ondrop=e=>{$('queueArea').classList.remove('drag');addSongs(Array.from(e.dataTransfer.files))};
document.querySelector('.mixArt').style.setProperty('--cover','url('+itemById.get(1).photo+')');

lock(true);list();choose(current);
restore().then(()=>{renderQueue();list();choose(current);displayCount();lock(false)});
