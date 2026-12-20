from PIL import Image
Image.MAX_IMAGE_PIXELS=None
for i,name in enumerate(('autumn_hill_view','drakensberg_solitary_mountain','kiara_9_dusk','farm_sunset')):
 a=Image.open('../raw/'+name+'.jpg')
 a.draft('RGB',(1800,900))
 a.resize((2048,1024),Image.Resampling.LANCZOS).save('../assets/sky%d.jpg'%i,quality=86)
