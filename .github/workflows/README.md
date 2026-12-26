# Video cerita 3D: Cuma Tukang Es

## Cara pakai
1. Buat repository baru di GitHub (public agar menit Actions gratis).
2. Ekstrak ZIP, unggah SEMUA isinya, termasuk folder `.github`.
   Jika `.github` tidak ikut terunggah, buat manual lewat "Add file > Create new file"
   dengan nama `.github/workflows/render.yml`, lalu tempel isinya.
3. Tab **Actions** > **Render Video** > **Run workflow**.
   - Tes pertama: resolusi 360, batas_detik 60.
   - Video penuh: resolusi 720, batas_detik 0.
4. Unduh artifact **video-final**.

## Mengganti suara dengan rekaman sendiri
Artifact **suara** berisi `daftar_baris.txt` (nomor, tokoh, kalimat).
Simpan rekaman sebagai `suara/0007.mp3` (nomor sesuai baris; wav/m4a/ogg juga bisa).
Baris tanpa rekaman otomatis memakai edge-tts. Jalankan dengan batas_detik 0 untuk daftar lengkap.

## Mengubah cerita
Edit `naskah.txt`. `#` judul bab, `@` adegan, `KODE: kalimat`.
Kode tokoh: N narator, K kamu, D Dion, I Ibu, R Rani, T Bu Tini, P Pak Darmo.
Jika menambah/menghapus baris, nomor rekaman ikut bergeser.

## Catatan
- Animasi digambar 12 fps (output 24 fps) agar render cepat.
- edge-tts memakai layanan suara online Microsoft secara tidak resmi. Cek ketentuannya sebelum monetisasi.
- Cerita fiksi; angka hanya ilustrasi, bukan saran investasi.
