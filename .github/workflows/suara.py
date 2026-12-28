"""Baca naskah.txt, buat audio per baris (rekaman di suara/ atau Supertonic 3), lalu timeline.json."""
import json, math, os, subprocess, sys
FPS = 12
# tokoh: (nama di caption, suara bawaan Supertonic, kecepatan)
SUARA = {
 'N': ('',          'M1', 1.00),
 'K': ('Kamu',      'M2', 1.00),
 'D': ('Dion',      'M3', 1.10),
 'I': ('Ibu',       'F1', 0.92),
 'R': ('Rani',      'F2', 1.08),
 'T': ('Bu Tini',   'F3', 1.08),
 'P': ('Pak Darmo', 'M4', 0.93),
 'G': ('Penagih',   'M5', 0.95),
 'S': ('Sari',      'F4', 1.00),
 'H': ('Pak RT',    'M4', 1.02),
 'O': ('Bos Pabrik','M5', 0.88),
}
def baca(path='naskah.txt'):
    rows, scene, bab, img, dekat = [], 'sendiri', '', '', False
    for s in open(path, encoding='utf-8'):
        s = s.strip()
        if not s: continue
        if s[0] == '#': bab = s[1:].strip(); continue
        if s[0] == '@': scene = s[1:]; continue
        if s[0] == '*': img = s[1:]; continue
        if s[0] == '^': dekat = True; continue
        who, text = s.split(':', 1)
        rows.append(dict(id=f'{len(rows)+1:04d}', who=who, text=text.strip(), scene=scene, bab=bab, img=img, dekat=dekat))
        bab, img, dekat = '', '', False
    return rows
def run(*a): return subprocess.run(a, check=True, capture_output=True, text=True).stdout
def durasi(f): return float(run('ffprobe','-v','error','-show_entries','format=duration','-of','csv=p=0',f))
_mesin = None
def tts(r, out):
    global _mesin
    if _mesin is None:
        from supertonic import TTS
        _mesin = TTS(auto_download=True)
    _, v, speed = SUARA[r['who']]
    wav, _ = _mesin.synthesize(r['text'], voice_style=_mesin.get_voice_style(voice_name=v), lang='id', speed=speed)
    _mesin.save_audio(wav, out)
MAKS = 178.0   # batas YouTube Shorts 3 menit
def main():
    batas = float(os.environ.get('BATAS_DETIK') or 0)
    jeda = min(float(os.environ.get('JEDA') or 0.35), 0.35)
    os.makedirs('build/a', exist_ok=True)
    rows, perkiraan = [], 0.0
    for r in baca():
        src = next((f'suara/{r["id"]}.{e}' for e in ('wav','mp3','m4a','ogg') if os.path.exists(f'suara/{r["id"]}.{e}')), None)
        if not src:
            src = f'build/a/{r["id"]}_tts.wav'
            if os.environ.get('TANPA_TTS'):
                run('ffmpeg','-y','-f','lavfi','-i','anullsrc=r=24000:cl=mono','-t',str(len(r['text'].split())/2.3),src)
            else:
                tts(r, src)
        r['src'], r['bicara'] = src, durasi(src)
        rows.append(r); perkiraan += r['bicara'] + jeda
        if batas and perkiraan >= batas: break
    # percepat sedikit kalau kepanjangan untuk Shorts
    perlu = sum(r['bicara'] for r in rows) / max(1.0, MAKS - len(rows)*(jeda+1/FPS))
    cepat = min(1.15, max(1.0, perlu)) if perlu > 0 else 1.0
    if perlu > 1.15 or len(rows)*(jeda+1/FPS) >= MAKS:
        print('::warning::Naskah terlalu panjang untuk Shorts, video akan lebih dari 3 menit. Cek naskah.txt.')
    timeline, t = [], 0.0
    for r in rows:
        bicara = r['bicara']/cepat
        frames = math.ceil((bicara + jeda) * FPS)
        run('ffmpeg','-y','-i',r.pop('src'),'-af',f'atempo={cepat:.4f},aresample=48000,apad','-ac','1','-t',f'{frames/FPS:.6f}',f'build/a/{r["id"]}.wav')
        r.update(start=t, frames=frames, bicara=bicara, nama=SUARA[r['who']][0])
        timeline.append(r); t += frames/FPS
    json.dump(timeline, open('build/timeline.json','w'), ensure_ascii=False)
    open('build/list.txt','w').write(''.join(f"file 'a/{r['id']}.wav'\n" for r in timeline))
    run('ffmpeg','-y','-f','concat','-safe','0','-i','build/list.txt','-c:a','aac','-b:a','160k','build/audio.m4a')
    open('build/daftar_baris.txt','w',encoding='utf-8').write(''.join(f"{r['id']}  {r['who']}  {r['text']}\n" for r in timeline))
    print(f'Durasi total: {t/60:.1f} menit, {len(timeline)} baris')
if __name__ == '__main__': main()
