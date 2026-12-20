from bs4 import BeautifulSoup
import glob,csv,os
read=lambda p:open(p,errors='replace').read()
f=open('assets/notices.txt','w')
def send(*a):print(*a,file=f)
send('THE LEGEND OF LORD JUNE   II   |   Media licences\nThe source art was cropped, layered, recoloured, scaled and lit. Maps are assembled from the following tile sets. Reuse of adapted art follows its original licence. Audio was trimmed, converted and mixed. Fonts were rasterized.\n')
send('Liberated Pixel Cup layers\nhttps://github.com/LiberatedPixelCup/Universal-LPC-Spritesheet-Character-Generator\n')
used=set(read('used').splitlines())
for row in csv.reader(open('raw/cred')):
 if row[0] in used or row[0].startswith("weapon/sword/arming/"):send('    '.join(row))
send('\nhttps://creativecommons.org/licenses/by-sa/3.0/\nhttps://creativecommons.org/licenses/by-sa/4.0/\nhttps://creativecommons.org/licenses/by/3.0/\nhttps://creativecommons.org/licenses/by/4.0/\nhttps://opengameart.org/content/oga-by-30-faq\nhttps://creativecommons.org/publicdomain/zero/1.0/')
for n in ('lpc-castle-mega-pack castle lpc-interior-castle-tiles lpc-animated-torch lpc-terrains lpctree lpc-flowers-plants-fungi-wood lpc-farm lpc-medieval-village-decorations lpc-revised-fully-configured-4-seasons-tilesets-for-tiled-map-editor lpc-thatched-roof-cottage lpc-mountains lpc-style-farm-animals forest-ambience sound2 rpgsfx folly').split():
 s=BeautifulSoup(open('raw/'+n,'rb'),'html.parser')
 send('\n'+s.title.text);send(s.find('link',rel='canonical')['href'])
 for q in ['author-submitter','field-collaborators','field-art-licenses','field-art-attribution']:
  e=s.select_one('.field-name-'+q)
  if e:send(e.get_text(' ',strip=True))
for n in glob.glob('ref/*/*/*CREDITS*')+['ref/foot/footsteps/'+k+'/license.txt' for k in ('tile','grass','gravel')]:
 if 'conifer' not in n:send('\n'+read(n))
send('Mixkit sound effects   https://mixkit.co/license/   603  623  1329  1331  1743')
send('\nPoly Haven photography and models    CC0   https://polyhaven.com/license')
for name in 'gothic_statue kite_shield ornate_medieval_dagger large_castle_door brass_candleholders autumn_hill_view teutonic_castle_moat castle_zavelstein_cellar roofless_ruins mossy_forest bellapais_abbey_cloister bellapais_abbey_ruins monkstown_castle drakensberg_solitary_mountain kiara_9_dusk farm_sunset forest_cave'.split():send('https://polyhaven.com/a/'+name)
for n in ['cinzel','spectral']:send('\n'+read('raw/'+n+'lic'))
for n in ['../raw/stb.h','../raw/stbi.h']:send(read(n)[-2400:])

import json
send("\nExpanded edition\nComposed for this chapter using the FluidR3 GM instrument samples by Frank Wen. https://github.com/gleitz/midi-js-soundfonts")
send(read("ftlic"))
send("Additional Mixkit effects https://mixkit.co/license/ 2785 2784 351 2776 2775 2781 1296 368 195 197 187 2175 2199 2400 2782")
for n in "lpc-city-inside lpc-house-interior-and-decorations lpc-revised-workshop-tilesets lpc-city-outside lpc-bazaar-rework lpc-revised-base-object-kit".split():
 s=BeautifulSoup(open('pool/'+n,'rb'),'html.parser')
 send('https://opengameart.org/content/'+n)
 for q in ['author-submitter','field-collaborators','field-art-licenses','field-art-attribution']:
  e=s.select_one('.field-name-'+q)
  if e:send(e.get_text(' ',strip=True))
send(read('tiles/Credits.txt'));send(read('tiles/Objects/Furniture/Credits.txt'))
send('\nBuild 2.3.0 | Three-dimensional assets and additional type')
send('Body, skin, costume, hair, accessories, expression and skeleton sources. MakeHuman Community. Derived export with refitted geometry, skin weights, UVs, colours and materials.')
send('https://www.makehumancommunity.org/content/license.html')
for n in sorted(glob.glob('models/*.names')):
 name=os.path.basename(n)[:-6]
 if name!='makehuman_system_assets':send('https://static.makehumancommunity.org/assets/assetpacks/'+name+'.html')
send('https://github.com/makehumancommunity/makehuman')
send('KayKit by Kay Lousberg. CC0. Structures, weapons, heraldry and landscape meshes, assembled into the scenes at runtime.')
for repo in ['Medieval-Hexagon-Pack','Dungeon-Remastered','Character-Pack-Adventures']:send('https://github.com/KayKit-Game-Assets/KayKit-'+repo+'-1.0')
send('Poly Pizza. CC0. Bell, tower and trees. Converted to game mesh format.')
for i in ['cILuaO115Y','ux44tbeQvj','qZtx0AHhcy','Mcd2zYqyww']:send('https://poly.pizza/m/'+i)
send('Jersey 10 from Google Fonts. https://fonts.google.com/specimen/Jersey+10')
send(read('assets/Jersey-OFL.txt'))
