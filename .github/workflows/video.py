"""Render satu bagian video: python video.py BAGIAN JUMLAH_BAGIAN TINGGI"""
import json, subprocess, sys, threading
from PIL import Image, ImageDraw, ImageFont
FPS = 12
SCENES = 'sendiri reuni dialog tawa freezer pesan pikul ibu dion kontrakan kaleng tini darmo rani gelap'.split()
WHO = 'NKDIRTP'
part, total, H = map(int, sys.argv[1:4]); W = H*16//9; S = H/360
tl = json.load(open('build/timeline.json', encoding='utf-8'))
frames = [(i, k) for i, r in enumerate(tl) for k in range(r['frames'])]
chunk = frames[len(frames)*part//total : len(frames)*(part+1)//total]
def font(n):
    for p in ('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',):
        return ImageFont.truetype(p, int(n*S))
F, FB = font(17), font(24)
proc = subprocess.Popen(['./render', str(W), str(H)], stdin=subprocess.PIPE, stdout=subprocess.PIPE)
def feed():
    for i, k in chunk:
        r = tl[i]; t = k/FPS
        spk = WHO.index(r['who']) if t < r['bicara'] else 0
        proc.stdin.write(f"{SCENES.index(r['scene'])} {k/r['frames']:.4f} {r['start']+t:.4f} {spk}\n".encode())
    proc.stdin.close()
threading.Thread(target=feed, daemon=True).start()
enc = subprocess.Popen(f'ffmpeg -y -loglevel error -f rawvideo -pix_fmt rgb24 -s {W}x{H} -r {FPS} -i - -r 24 -c:v libx264 -preset medium -crf 20 -pix_fmt yuv420p bagian_{part:02d}.mp4'.split(), stdin=subprocess.PIPE)
def caption(d, r, k):
    words = r['text'].split()
    w = [len(x)+2 for x in words]
    pos = min(k/FPS / max(r['bicara'], .1), .999) * sum(w)
    i = 0
    while pos >= w[i]: pos -= w[i]; i += 1
    a = i//7*7; line = words[a:a+7]
    if r['nama'] and a == 0: line = [r['nama']+':'] + line; i += 1
    j = i - a
    size = F; lw = d.textlength(' '.join(line), font=size)
    if lw > W*.95: size = font(17*W*.95/lw/1.02); lw = d.textlength(' '.join(line), font=size)
    x = (W-lw)/2
    d.rounded_rectangle([x-10*S, H-44*S, x+lw+10*S, H-10*S], 8*S, fill=(10,10,16))
    for n, word in enumerate(line):
        d.text((x, H-27*S), word, font=size, anchor='lm', fill=(255,205,50) if n == j else 'white')
        x += d.textlength(word+' ', font=size)
for i, k in chunk:
    raw = proc.stdout.read(W*H*3)
    if len(raw) != W*H*3: raise SystemExit('renderer berhenti')
    im = Image.frombytes('RGB', (W, H), raw); d = ImageDraw.Draw(im); r = tl[i]
    caption(d, r, k)
    if r['bab'] and k < 3*FPS:
        d.text((W/2, 30*S), r['bab'], font=FB, anchor='mm', fill=(255,205,50), stroke_width=int(3*S), stroke_fill='black')
    if r['scene'] == 'pesan' and r['who'] == 'D':
        d.rounded_rectangle([370*S, 70*S, 610*S, 180*S], 20*S, fill=(240,242,246))
        for n, s in enumerate(['Dion', 'Bro, bisa ketemu?', 'Jangan bilang anak-anak.']):
            d.text((390*S, (92+n*30)*S), s, font=F, anchor='lm', fill=(30,70,140))
    enc.stdin.write(im.tobytes())
enc.stdin.close(); enc.wait(); proc.wait()
sys.exit(enc.returncode or proc.returncode)
