from fetch import *
import re,zipfile
def package(k):
 fn=k+'.zip'
 for u in re.findall('href="([^"]+.zip)"',open(k).read())[:2]:
  if os.path.exists(fn) and zipfile.is_zipfile(fn):break
  try:
   with requests.get(u,stream=True,timeout=110) as r:
    if r.ok:
     with open(fn,'wb')as f:
      for b in r.iter_content(1048576):f.write(b)
  except:continue
 if os.path.exists(fn):
  print(k,os.path.getsize(fn),flush=True)
  with zipfile.ZipFile(fn) as z:
   open(k+'.names','w').write('\n'.join(z.namelist()))
if __name__=='__main__':
 with c.ThreadPoolExecutor(5) as p:list(p.map(package,sys.argv[1:]))
