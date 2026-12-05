SiPus - Sistem Peminjaman Perpustakaan Mini
Tugas Besar Pemrograman dan Struktur Data

Kelompok : [10]
Anggota 1: [Komang Pria Bramanda Satria Montana] / [260530911046]
Anggota 2: [Thaddeus Marvell Harsono] / [260530911108]
Repositori: [https://github.com/priabramanda/Sipus-Kelompok-10.git]

KOMPILASI (C++17, GCC/MinGW, tanpa warning dengan -Wall)
  Program utama : g++ -std=c++17 -Wall main.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp util.cpp tampilan.cpp -o sipus
  Program uji   : g++ -std=c++17 -Wall uji.cpp  buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp util.cpp tampilan.cpp -o uji
  (atau cukup: make)

MENJALANKAN
  ./sipus      (Windows: sipus.exe)   -> aplikasi menu
  ./uji                               -> 40 kasus uji otomatis

PENGUJIAN MEMORI (AddressSanitizer)
  make asan
  ./uji_asan
  ./sipus_asan

FITUR TAMBAHAN
  (a) Penyimpanan berkas: menu 8 / otomatis saat keluar -> sipus_buku.txt,
      sipus_anggota.txt, sipus_transaksi.txt (dimuat otomatis saat program dibuka)
  (b) Merge sort rekursif + perbandingan jumlah perbandingan dengan bubble sort
      (menu 3 -> pilihan 2 dan 4)

TAMPILAN KONSOL (tampilan.cpp)
  Otomatis: terminal -> bingkai Unicode + warna; di-pipe -> ASCII polos.
  Pengaturan manual: NO_COLOR=1 (tanpa warna), SIPUS_ASCII=1 (bingkai ASCII),
  SIPUS_WARNA=1 (paksa warna + Unicode walau keluaran bukan terminal).

CATATAN ASUMSI
  - Format tanggal masukan: hari bulan tahun (mis. 3 11 2026) atau 3/11/2026.
  - Pencarian kode (menu 6 -> 2) mengurutkan data menurut kode lebih dulu
    karena binary search mensyaratkan data terurut.
  - Rekap dibuat per tahun yang dipilih (tahun dari tanggal pinjam).
  - Transaksi milik buku yang sudah dihapus tidak dihitung di rekap.
