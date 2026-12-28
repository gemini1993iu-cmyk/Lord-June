"""Compile the rented room with the same atlas and support masks as the keep."""
from pathlib import Path
exec(Path("pipeline/keep.py").read_text().split("# Sleeping chamber,")[0])
site='Brass Hart'
interior(4,640,448,hue(oak,.94,.87,.85),WOOD,'oak')
# One plain bed and a packed chest, a rag rug over the loose board.
wall(123,89,18,3,2,3,1,(92,31))
prop(127,231,6,14,0,1,3,(52,145))
place(fragment('Chests',1,0,1,1),124,283,56,22)
prop(148,373,11,10,36.25,3,2.75,(99,62),0,0)
# One window, storage for a change of clothes and a basin by the door.
wall(301,120,3,4,15,1,2,(52,91))
prop(220,162,14,0,0,2,3,(66,101),22)
place(fragment('Buckets',0,0),549,352,41,16)
place(fragment('Planters',4,1,1,2),60,193,37,11)
# Breakfast paid for, a letter and his quarterly bill on the writing table.
mat(451,172,4,4,(.74,.68,.58))
prop(529,242,20,3,3,3,2,(132,88))
wall(488,211,11,8,3,1,1,(32,32))
prop(514,202,6,9,2,1,1,(24,21),0,0)
wall(529,213,6,6,1,1,1,(26,26))
wall(564,205,11,7,13,1,1,(29,33))
place(fragment('ChairsDining',1,0,1,1),526,289,47,16)
prop(394,166,6,4,8,2,1,(77,37),15)
wall(395,87,6,7,1,1,.5,(70,40))
wall(540,105,6,9,0,1,1,(55,51))
glow(296,127,139,(16,30,48))
glow(563,184,110,(66,32,6))
def dress(z):pass
finish((1,.98,.97))
