from fetch import fetch
ids=['203c2af9-cd8b-47d0-b8d5-424b9c4448f7','fe8e639d-f07d-4512-a38d-3519b44a5fdc','24cf9df9-435f-408e-971b-640d670ce973','d12c21bd-a5d1-41c9-b370-28e3708e61cc','457b2397-4bfb-41c4-862d-82d1592b2a5f']
if __name__=='__main__': fetch({'valley%d.glb'%i:'https://static.poly.pizza/'+x+'.glb' for i,x in enumerate(ids)})
