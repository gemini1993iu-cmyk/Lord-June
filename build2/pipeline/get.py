import subprocess as sp,concurrent.futures,os,sys
def get(e):
 n,url=e
 out=sp.run(['curl','-L','--max-time','49','-sS','-o','pool/'+n,'-w','%{http_code}  %{size_download}',url],capture_output=True,text=True)
 print(n,out.stdout,out.stderr.strip(),flush=True)
if __name__=='__main__':
 with concurrent.futures.ThreadPoolExecutor(7) as p:
  list(p.map(get,[l.strip().split(' ',1) for l in sys.stdin if l.strip()]))
