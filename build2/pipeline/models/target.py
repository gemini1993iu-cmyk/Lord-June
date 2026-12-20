from fetch import *
import re
src='https://raw.githubusercontent.com/makehumancommunity/makehuman/master/'
d={}
for j in json.load(open('mhg'))['tree']:
 p=j['path'];name=p.split('/')[-1]
 if name=='base.obj' or (p.endswith('.target') and re.match(r'^((caucasian|african|asian|universal)-(fe)?male-(young|old)(-averagemuscle-(averageweight|maxweight)|-maxmuscle-averageweight)?|nose-(hump-incr|curve-convex|greek-incr|scale-horiz-incr|scale-vert-incr)|chin-(prominent-incr|width-incr|height-incr)|head-(age-incr|fat-incr|round|square|diamond|triangular)|eyebrows-(angle-down|trans-down)|[rl]-cheek-(bones|volume)-incr|mouth-(angles-(up|down)|laugh-lines-in))\.target$',name)):d[name]=src+p
 if "/expression/units/caucasian/" in p and ('closure' in name or 'jaw' in name):d[name]=src+p
fetch(d)
fetch({'dungeon':'https://api.github.com/repos/KayKit-Game-Assets/KayKit-Dungeon-Remastered-1.0/git/trees/main?recursive=1','hex':'https://api.github.com/repos/KayKit-Game-Assets/KayKit-Medieval-Hexagon-Pack-1.0/git/trees/main?recursive=1','castle':'https://kenney.nl/assets/castle-kit','nature':'https://kenney.nl/assets/nature-kit','medieval':'https://kenney.nl/assets/medieval-town-base'})
