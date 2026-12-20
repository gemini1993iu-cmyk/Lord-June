import requests,concurrent.futures as c,os,sys,json
def get(item):
 n,u=item
 if os.path.isfile(n) and os.path.getsize(n)>2000:return
 try:
  r=requests.get(u,timeout=45);print(n,r.status_code,len(r.content),flush=True)
  if r.ok:open(n,'wb').write(r.content)
 except Exception as e:print(n,e)
def fetch(d):
 with c.ThreadPoolExecutor(7) as p:list(p.map(get,d.items()))
if __name__=='__main__':
 d={k:'https://static.makehumancommunity.org/assets/assetpacks/'+k+'.html' for k in 'hair01 bodyparts05 suits02 hair03 bodyparts06 makhuman_system_assets'.split()}
 d.update(qu='https://quaternius.com/',mhg='https://api.github.com/repos/makehumancommunity/makehuman/git/trees/master?recursive=1',mdat='https://api.github.com/repos/makehumancommunity/makehuman-assets/git/trees/main?recursive=1',qg='https://api.github.com/users/Quaternius/repos',mhlist='https://api.github.com/users/makehumancommunity/repos?per_page=100',hf='https://api.github.com/repos/absolute-quantum/cats-blender-plugin',opengame='https://opengameart.org/art-search-advanced?field_art_tags_tid=medieval&field_art_type_tid%5B%5D=10')
 fetch(d)
