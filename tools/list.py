import sys, re
for f in sys.argv[1:]:
 s=open('raw/'+f).read()
 print(f,'  '.join(a+' '+b.strip() for a,b in re.findall('preview-url-value="[^"]*/(\\d+)-preview.mp3".*?__title">\\s*(.*?)\\s*</h2>',s,16)))
