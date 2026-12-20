from fetch import *
base='https://raw.githubusercontent.com/KayKit-Game-Assets/KayKit-'
d={'rig':'https://raw.githubusercontent.com/makehumancommunity/makehuman/master/makehuman/data/rigs/default_weights.mhw'}
for k,repo in [('hex','Medieval-Hexagon-Pack'),('dungeon','Dungeon-Remastered'),('adv','Character-Pack-Adventures')]:
 names="floor_tile_large floor_tile_small_broken_A wall wall_broken wall_arched pillar pillar_decorated stairs arch banner_patternA_red banner_patternA_blue banner_shield_blue coffin building_castle_blue building_church_blue building_home_A_blue building_tower_A_blue building_bridge_A tree_single_A tree_single_B mountain_A mountain_B rock_single_C building_watermill_blue shield_badge_color sword_1handed staff".split()
 for q in json.load(open(k))['tree']:
  p=q['path'];f=p.split('/')[-1]
  if f.split('.')[0] in names and 'gltf/' in p and not f.endswith('.import') or f.endswith('.png')and 'gltf' in p and q['size']<250000:
   d[f]=base+repo+'-1.0/main/'+p
fetch(d)
