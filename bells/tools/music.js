'use strict';
const $=id=>document.getElementById(id), json=id=>JSON.parse($(id).textContent);
const info=json('patch'), scenes=json('catalog'), pictures=json('pictures');
const width=49, limit=1024**3, rate=24000;
const audio=$('player'), library=$('library'), filter=$('filter'), search=$('search');
const itemById=new Map(scenes.map(s=>[s.id,s])), assigned=new Map();
let db=null, current=scenes[0], previewURL, busy=false, page=0, fallbackPersonal=false;
const pretty=bytes=>(bytes/1048576).toFixed(1)+' MB';
function report(message='',error=false){
 $('report').textContent=message;
 $('report').classList.toggle('error',error);
}
function lock(state){
 busy=state;
 for(const id of ['get','export','pick','replace','remove','base'])$(id).disabled=state;
}
function showPage(){
 let studio=location.hash!=='#game'&&(location.hash==='#music'||/\/music\/?$/.test(location.pathname)||location.protocol==='file:');
 $('game').hidden=studio;$('studio').hidden=$('editor').hidden=!studio;
 $('gameTab').classList.toggle('active',!studio);$('musicTab').classList.toggle('active',studio);
 if(!studio)audio.pause();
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
   if(itemById.has(entry.id)&&entry.pcm instanceof Blob&&entry.pcm.size<=600*rate*4&&entry.pcm.size%4===0)assigned.set(entry.id,entry);
  }
 }catch{temporary()}
}
const total=()=>[...assigned.values()].reduce((n,t)=>n+t.pcm.size,info.size+width*4+8);
function displayCount(){
 const n=assigned.size;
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
  const small=document.createElement('small');small.textContent=t?t.name:'Original';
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
 const t=assigned.get(s.id);
 $('pick').hidden=$('original').hidden=!!t;$('userTrack').hidden=!t;
 audio.pause();audio.removeAttribute('src');audio.load();
 if(previewURL)URL.revokeObjectURL(previewURL);
 if(t){
  $('trackName').textContent=t.name;$('trackName').title=t.name;
  // The preview uses the converted samples the game will actually play.
  const h=new ArrayBuffer(44),v=new DataView(h);
  function ascii(i,str){for(const c of str)v.setUint8(i++,c.charCodeAt(0))}
  ascii(0,'RIFF');v.setUint32(4,36+t.pcm.size,true);ascii(8,'WAVEfmt ');
  [16,131073,rate,rate*4,1048580].forEach((x,i)=>v.setUint32(16+i*4,x,true));
  ascii(36,'data');v.setUint32(40,t.pcm.size,true);
  previewURL=URL.createObjectURL(new Blob([h,t.pcm],{type:'audio/wav'}));audio.src=previewURL;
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
 if(!$('game').hidden)view(page+d);else step(d);
});
async function convert(file,id){
 if(!file.size||file.size>120*1024*1024)throw Error('Choose a nonempty audio file up to 120 MB.');
 let buffer;
 try{
  const ctx=new OfflineAudioContext(2,1,rate);
  buffer=await ctx.decodeAudioData(await file.arrayBuffer());
 }catch{throw Error('This audio could not be read. Try an MP3 or WAV file.')}
 if(!buffer.length||buffer.length>rate*600)throw Error('Choose a track up to ten minutes long.');
 if(total()-(assigned.get(id)?.pcm.size||0)+buffer.length*4>limit)throw Error('This would exceed 1 GB. Try a shorter file.');
 if(buffer.numberOfChannels>2){
  const mix=new OfflineAudioContext(2,buffer.length,rate),source=mix.createBufferSource();
  source.buffer=buffer;source.connect(mix.destination);source.start();buffer=await mix.startRendering();
 }
 const left=buffer.getChannelData(0),right=buffer.numberOfChannels===1?left:buffer.getChannelData(1);
 const pcm=new ArrayBuffer(buffer.length*4),out=new DataView(pcm);
 for(let i=0;i<left.length;i++){
  out.setInt16(4*i,Math.round(Math.max(-1,Math.min(1,left[i]))*32767),true);
  out.setInt16(4*i+2,Math.round(Math.max(-1,Math.min(1,right[i]))*32767),true);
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
  report(remove?'Original audio restored for '+s.name+'.':'Added to '+s.name+'. Preview below or choose another scene.');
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
const decode=s=>Uint8Array.from(atob(s),c=>c.charCodeAt(0));
async function stock(file){
 if(!window.crypto?.subtle)throw Error('Open in a current version of Edge or Chrome on your PC.');
 if(!file&&$('offline').textContent.length)return checked(decode($('offline').textContent),info.sha256,info.size);
 if(!file&&location.protocol!=='file:'){
  try{
   const res=await fetch('/download/'+info.file);
   if(res.ok)return await checked(new Uint8Array(await res.arrayBuffer()),info.sha256,info.size);
  }catch{ /* The small launcher can also retrieve the immutable shared parts. */ }
 }
 let old=new Uint8Array(info.base.bytes);
 if(file){
  if(file.size!==old.length)throw Error('Use the original 5.6.0 Windows game.');
  old.set(new Uint8Array(await file.arrayBuffer()));
 }else{
  let pos=0;
  for(const part of info.base.parts){
   report('Downloading verified game data… '+Math.floor(pos*100/old.length)+'%');
   const res=await fetch(info.url+part.file,{signal:AbortSignal.timeout(90000)});
   if(!res.ok)throw Error('Could not load the shared game files.');
   old.set(await checked(new Uint8Array(await res.arrayBuffer()),part.sha256,part.bytes),pos);pos+=part.bytes;
  }
 }
 await checked(old,info.base.sha256,info.base.bytes);
 const gz=decode(info.data);
 const bytes=new Uint8Array(await new Response(new Blob([gz]).stream().pipeThrough(new DecompressionStream('gzip'))).arrayBuffer());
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
 lock(true);audio.pause();report('Preparing the Windows game…');$('fallback').hidden=true;
 try{
  const parts=[await stock(file)];
  let filename=info.file;
  if(personal&&assigned.size){
   const lengths=new DataView(new ArrayBuffer(width*4));
   for(let i=0;i<width;i++){
    const track=assigned.get(i);if(!track)continue;
    lengths.setUint32(i*4,track.pcm.size,true);parts.push(track.pcm);
   }
   parts.push(lengths,'BELLPCM1');filename=filename.replace('.exe','-My-Music.exe');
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
$('base').onchange=e=>{const f=e.target.files[0];e.target.value='';if(f)download(fallbackPersonal,f)};
$('export').onclick=()=>download(true);$('get').onclick=()=>download(false);
lock(true);list();choose(current);
restore().then(()=>{list();choose(current);displayCount();lock(false)});
