import re,sys
for n in sys.argv[1:]:
 a=open('raw/'+n).read().replace('\\u002F','/')
 seen=set()
 for r in a.split('"title":"')[1:]:
  b=re.search(r'([\w-]{36}).webp","publicID":"([^"]+)","licence":"CC0',r[:700])
  if b and b[1] not in seen:
   print(n+str(len(seen)),r.split('"')[0],b[1],b[2])
   seen.add(b[1])
   if len(seen)>6:break
