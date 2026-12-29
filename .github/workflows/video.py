"""Render satu bagian video: python video.py BAGIAN JUMLAH_BAGIAN TINGGI"""
import json, random, subprocess, sys, threading
from PIL import Image, ImageDraw, ImageFont
FPS = 12
SCENES = 'sendiri reuni dialog tawa freezer pesan pikul ibu dion kontrakan kaleng tini darmo rani gelap antar hp catat pabrik gerobak papan sorak tinidion tagih sari sepakat salam gang jahit balai jembatan dalampabrik kantor pelabuhan'.split()
WHO = 'NKDIRTPGSHO'
part, total, W = map(int, sys.argv[1:4]); H = W*16//9; S = W/360   # 9:16, angka resolusi = lebar
tl = json.load(open('build/timeline.json', encoding='utf-8'))
frames = [(i, k) for i, r in enumerate(tl) for k in range(r['frames'])]
chunk = frames[len(frames)*part//total : len(frames)*(part+1)//total]
def font(n):
    for p in ('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',):
        return ImageFont.truetype(p, int(n*S))
F, FB = font(17), font(24)
proc = subprocess.Popen(['./render', str(W), str(H)], stdin=subprocess.PIPE, stdout=subprocess.PIPE)
GAMBAR = {'freezer': 4, 'kontrakan': 9, 'pabrik': 18}   # imajinasi berupa adegan 3D
def feed():
    for i, k in chunk:
        r = tl[i]; t = k/FPS
        spk = WHO.index(r['who']) if t < r['bicara'] else 0
        img = r.get('img', '')
        zm = 2 if r.get('dekat') and r['who'] in 'NK' else (1 if r['who'] != 'N' else 0)
        sc = SCENES.index(r['scene'])
        proc.stdin.write(f"{sc} {k/r['frames']:.4f} {r['start']+t:.4f} {spk} {zm} {int(bool(img))}\n".encode())
        if img in GAMBAR:
            proc.stdin.write(f"{GAMBAR[img]} {k/r['frames']:.4f} {r['start']+t:.4f} 0 0 0\n".encode())
        proc.stdin.flush()
    proc.stdin.close()
threading.Thread(target=feed, daemon=True).start()
enc = subprocess.Popen(f'ffmpeg -y -loglevel error -f rawvideo -pix_fmt rgb24 -s {W}x{H} -r {FPS} -i - -r 24 -c:v libx264 -preset medium -crf 20 -pix_fmt yuv420p bagian_{part:02d}.mp4'.split(), stdin=subprocess.PIPE)
def fit(d, text, n, maks):
    f = font(n); w = d.textlength(text, font=f)
    return f if w <= maks else font(n*maks/w*.98)
def caption(d, r, k):
    words = r['text'].split()
    w = [len(x)+2 for x in words]
    pos = min(k/FPS / max(r['bicara'], .1), .999) * sum(w)
    i = 0
    while pos >= w[i]: pos -= w[i]; i += 1
    a = i//4*4; line = words[a:a+4]; j = i - a
    y = H*.76
    size = fit(d, ' '.join(line), 24, W*.88); lw = d.textlength(' '.join(line), font=size)
    x = (W-lw)/2
    d.rounded_rectangle([x-10*S, y-22*S, x+lw+10*S, y+22*S], 10*S, fill=(10,10,16))
    for n, word in enumerate(line):
        d.text((x, y), word, font=size, anchor='lm', fill=(255,205,50) if n == j else 'white')
        x += d.textlength(word+' ', font=size)
    if r['nama']:
        d.text((W/2, y-40*S), r['nama'], font=F, anchor='mm', fill='white', stroke_width=int(2*S), stroke_fill='black')
def imajinasi(im, r, k):
    bw, bh = int(W*.74), int(W*.56)
    jenis = r['img']
    if jenis in GAMBAR:
        raw = proc.stdout.read(W*H*3)
        g = Image.frombytes('RGB', (W, H), raw).crop((0, int(H*.30), W, int(H*.30)+int(W*bh/bw))).resize((bw, bh))
    else:
        g = Image.new('RGB', (bw, bh), (245, 248, 252)); d = ImageDraw.Draw(g)
        p = min(1, k/max(1, r['frames']*.7))
        if jenis == 'uang':
            for n in range(int(2+p*10)):
                x = bw*.12 + (n % 4)*bw*.2; y = bh*.72 - (n//4)*bh*.2
                d.rounded_rectangle([x, y, x+bw*.17, y+bh*.13], 6*S, fill=(70,170,100), outline=(20,80,40), width=int(2*S))
                d.text((x+bw*.085, y+bh*.065), 'Rp', font=F, anchor='mm', fill='white')
        else:
            naik = [(0,.8),(.2,.66),(.4,.55),(.6,.38),(.8,.26),(1,.12)]
            if jenis == 'ambruk': naik = [(0,.3),(.25,.18),(.45,.14),(.55,.5),(.7,.75),(1,.92)]
            warna = (210,50,50) if jenis == 'ambruk' else (30,160,80)
            pts = [(bw*(.1+.8*x), bh*y) for x, y in naik]
            n = max(2, int(p*len(pts))+1)
            d.line(pts[:n], fill=warna, width=int(9*S), joint='curve')
            d.text((bw/2, bh*.9), 'HILANG!' if jenis == 'ambruk' else 'Untung cepat?', font=FB, anchor='mm', fill=warna)
    pop = min(1.0, .5 + k/6)
    w, h = int(bw*pop), int(bh*pop)
    g = g.resize((w, h))
    cx, cy = W//2, int(H*.08)+bh//2
    d = ImageDraw.Draw(im)
    for n, rr in enumerate((13, 8)):
        y = cy + h//2 + (14+n*24)*S; x = cx - (n*18)*S
        d.ellipse([x-rr*S, y-rr*S, x+rr*S, y+rr*S], fill='white')
    m = Image.new('L', (w, h), 0); ImageDraw.Draw(m).rounded_rectangle([0, 0, w-1, h-1], int(48*S*pop), fill=255)
    d.rounded_rectangle([cx-w//2-6*S, cy-h//2-6*S, cx+w//2+6*S, cy+h//2+6*S], int(52*S*pop), fill='white')
    im.paste(g, (cx-w//2, cy-h//2), m)
for i, k in chunk:
    raw = proc.stdout.read(W*H*3)
    if len(raw) != W*H*3: raise SystemExit('renderer berhenti')
    im = Image.frombytes('RGB', (W, H), raw); r = tl[i]
    if r.get('img'): imajinasi(im, r, k)
    d = ImageDraw.Draw(im)
    if r['scene'] == 'gang':   # hujan
        acak = random.Random(k*7919 + i)
        for _ in range(150):
            x = acak.random()*W; y = acak.random()*H
            d.line([x, y, x-5*S, y+acak.uniform(16, 30)*S], fill=(190,210,235), width=max(1, int(S)))
    caption(d, r, k)
    if r['bab'] and k < 3*FPS and not r.get('img'):
        d.text((W/2, H*.11), r['bab'], font=fit(d, r['bab'], 26, W*.9), anchor='mm', fill=(255,205,50), stroke_width=int(3*S), stroke_fill='black')
    if r['scene'] == 'pesan' and r['who'] == 'D':
        d.rounded_rectangle([50*S, 100*S, 310*S, 200*S], 20*S, fill=(240,242,246))
        for n, t in enumerate(['Dion', 'Bro, bisa ketemu?', 'Jangan bilang anak-anak.']):
            d.text((68*S, (122+n*28)*S), t, font=F, anchor='lm', fill=(30,70,140))
    enc.stdin.write(im.tobytes())
enc.stdin.close(); enc.wait(); proc.wait()
sys.exit(enc.returncode or proc.returncode)
