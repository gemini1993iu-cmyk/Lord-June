"""Bundle the HTML as a direct browser download. The EXE stays in the signed-in download folder."""
from pathlib import Path
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED
import hashlib, os
os.chdir(Path(__file__).resolve().parents[1])
launcher=Path("Download-Lord-June.html").read_bytes()
assert b"Lord-June-Build-6.3.0.exe" in launcher
zip_path=Path("release/Lord-June-6.3.0-Launcher.zip")
label="Lord-June-6.3.0.html"
with ZipFile(zip_path,"w") as z:
    z.writestr(ZipInfo(label),launcher,compress_type=ZIP_DEFLATED)
with ZipFile(zip_path) as z:
    assert z.namelist()==[label] and z.read(label)==launcher
print(hashlib.sha256(zip_path.read_bytes()).hexdigest(),zip_path)
