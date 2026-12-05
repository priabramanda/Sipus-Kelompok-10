#include <iostream>
#include <cstdio>
#include "sipus.h"
using namespace std;

int lulus = 0, gagal = 0;
void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << endl;
    kondisi ? lulus++ : gagal++;
}

static void siapkan(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t) {
    inisialisasi(b, 2); inisialisasi(a, 2); inisialisasi(t, 2);
    tambahBuku(b, {"BK-001", "Algoritma", "Budi", 0, 2023, 5, 0});
    tambahBuku(b, {"BK-002", "Struktur Data", "Wati", 1, 2024, 5, 0});
    tambahBuku(b, {"BK-003", "Basis Data", "Sari", 0, 2022, 1, 0});
    tambahAnggota(a, {"AG-001", "Ani", "Informatika", 0});
    tambahAnggota(a, {"AG-002", "Beni", "Sistem Informasi", 0});
}

int main() {

    DaftarBuku d;
    inisialisasi(d, 2);
    tambahBuku(d, {"BK-002", "Struktur Data", "Wati", 0, 2024, 3, 0});
    tambahBuku(d, {"BK-001", "Algoritma", "Budi", 0, 2023, 1, 0});
    tambahBuku(d, {"BK-003", "Basis Data", "Sari", 1, 2022, 2, 0});
    cek(d.n == 3 && d.kapasitas >= 3, "F1 array buku membesar");
    Buku ganda = {"BK-001", "X", "Y", 0, 2020, 1, 0};
    cek(!tambahBuku(d, ganda), "F1 kode ganda ditolak");
    cek(!tambahBuku(d, {"BK1", "X", "Y", 0, 2020, 1, 0}), "F1 format kode salah ditolak");
    cek(!tambahBuku(d, {"BK-009", "X", "Y", 9, 2020, 1, 0}), "F1 kategori di luar rentang ditolak");
    cek(ubahBuku(d, "BK-001", {"BK-001", "Algoritma Lanjut", "Budi", 0, 2023, 4, 0}) &&
            cariKode(d, "BK-001")->judul == "Algoritma Lanjut" && cariKode(d, "BK-001")->stok == 4,
        "F1 ubah data buku");
    cek(hapusBuku(d, "BK-002") && d.n == 2 && cariKode(d, "BK-002") == nullptr,
        "F1 hapus buku");
    cek(!hapusBuku(d, "BK-999"), "F1 hapus kode tidak ada gagal");

    tambahBuku(d, {"BK-002", "Struktur Data", "Wati", 0, 2024, 3, 0});
    urutkanKode(d);
    int pos = binarySearchKode(d.data, 0, d.n - 1, "BK-003");
    cek(pos == 2, "F5 binary search rekursif menemukan BK-003");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-777") == -1, "F5 kode tidak ada -> -1");
    cek(cariKode(d, "BK-777") == nullptr, "F5 cariKode mengembalikan nullptr");
    cek(judulMengandung("Struktur Data", "dAtA") && !judulMengandung("Algoritma", "data"),
        "F5 cari judul tidak peka huruf besar/kecil");

    long cmp = urutkanJudul(d);
    cek(d.data[0].judul == "Algoritma Lanjut" && d.data[1].judul == "Basis Data" &&
            d.data[2].judul == "Struktur Data" && cmp > 0,
        "F6 merge sort judul menaik");
    d.data[0].totalDipinjam = 1; d.data[1].totalDipinjam = 9; d.data[2].totalDipinjam = 4;
    urutkanDipinjam(d);
    cek(d.data[0].totalDipinjam == 9 && d.data[0].judul == "Basis Data" &&
            d.data[2].totalDipinjam == 1,
        "F6 urut jumlah dipinjam menurun (record utuh tertukar)");
    bebaskan(d);
    cek(d.data == nullptr, "F1 memori dibebaskan");

    DaftarBuku b; DaftarAnggota a; DaftarTransaksi t;
    siapkan(b, a, t);
    cek(a.n == 2 && !tambahAnggota(a, {"AG-001", "Dobel", "TI", 0}), "F2 ID anggota ganda ditolak");
    tambahAnggota(a, {"AG-003", "Cici", "TI", 0});
    cek(a.n == 3 && a.kapasitas >= 3, "F2 array anggota membesar");
    cek(ubahAnggota(a, "AG-003", "Cici Baru", "Matematika") &&
            cariAnggota(a, "AG-003")->nama == "Cici Baru", "F2 ubah anggota");

    Tanggal p = {3, 11, 2026};
    cek(pinjamBuku(t, b, a, "AG-001", "BK-001", p) && cariKode(b, "BK-001")->stok == 4 &&
            cariAnggota(a, "AG-001")->sedangPinjam == 1 && t.n == 1,
        "F3 pinjam sukses: stok, jumlah pinjam, transaksi berubah");
    cek(!pinjamBuku(t, b, a, "AG-009", "BK-001", p), "F3 anggota tidak ada ditolak");
    cek(!pinjamBuku(t, b, a, "AG-001", "BK-999", p), "F3 buku tidak ada ditolak");
    pinjamBuku(t, b, a, "AG-001", "BK-002", p);
    pinjamBuku(t, b, a, "AG-001", "BK-001", p);
    string pesan;
    cek(!pinjamBuku(t, b, a, "AG-001", "BK-002", p, &pesan) &&
            cariAnggota(a, "AG-001")->sedangPinjam == 3 && t.n == 3,
        "F3 batas: buku ke-4 ditolak");
    pinjamBuku(t, b, a, "AG-002", "BK-003", p);
    cek(!pinjamBuku(t, b, a, "AG-002", "BK-003", p) && cariKode(b, "BK-003")->stok == 0,
        "F3 batas: stok 0 ditolak");
    cek(!pinjamBuku(t, b, a, "AG-002", "BK-001", Tanggal{31, 2, 2026}), "F3 tanggal tidak valid ditolak");
    cek(!hapusBuku(b, "BK-003", t) && cariKode(b, "BK-003") != nullptr,
        "F1 buku yang masih dipinjam tidak boleh dihapus");

    int telat = -1, denda = -1;
    cek(kembalikanBuku(t, b, a, 1, Tanggal{10, 11, 2026}, telat, denda) && telat == 0 && denda == 0,
        "F4 kembali tepat waktu (hari ke-7) tanpa denda");
    cek(kembalikanBuku(t, b, a, 2, Tanggal{13, 11, 2026}, telat, denda) && telat == 3 && denda == 3000,
        "F4 kembali terlambat 3 hari -> denda Rp3.000");
    cek(!kembalikanBuku(t, b, a, 2, Tanggal{14, 11, 2026}), "F4 transaksi sudah selesai ditolak");
    cek(!kembalikanBuku(t, b, a, 99, Tanggal{14, 11, 2026}), "F4 nomor transaksi tidak ada ditolak");
    cek(cariAnggota(a, "AG-001")->sedangPinjam == 1 && cariKode(b, "BK-001")->stok == 4 &&
            cariKode(b, "BK-002")->stok == 5,
        "F4 pengembalian memulihkan stok dan jumlah pinjam");
    cek(selisihHari(Tanggal{28, 2, 2024}, Tanggal{1, 3, 2024}) == 2 &&
            selisihHari(Tanggal{31, 12, 2025}, Tanggal{1, 1, 2026}) == 1,
        "F4 selisih hari lintas bulan/tahun dan tahun kabisat");

    cek(totalDendaRekursif(t.data, t.n) == 3000, "F8 total denda rekursif");
    cek(totalDendaRekursif(t.data, 0) == 0, "F8 total denda untuk array kosong = 0");
    cek(riwayatAnggota(t.data, t.n, "AG-001", false) == 3 &&
            riwayatAnggota(t.data, t.n, "AG-002", false) == 1 &&
            riwayatAnggota(t.data, t.n, "AG-005", false) == 0,
        "F8 riwayat transaksi anggota rekursif");

    DaftarBuku b2; DaftarAnggota a2; DaftarTransaksi t2;
    siapkan(b2, a2, t2);
    pinjamBuku(t2, b2, a2, "AG-001", "BK-001", Tanggal{3, 11, 2026});
    pinjamBuku(t2, b2, a2, "AG-002", "BK-002", Tanggal{5, 11, 2026});
    pinjamBuku(t2, b2, a2, "AG-001", "BK-003", Tanggal{10, 1, 2026});
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(t2, b2, rekap, 2026);
    int total = 0;
    for (int i = 0; i < JML_KATEGORI; i++)
        for (int j = 0; j < JML_BULAN; j++) total += rekap[i][j];
    cek(rekap[0][10] == 1 && rekap[1][10] == 1 && rekap[0][0] == 1 && total == 3,
        "F7 isi rekap kategori x bulan");
    cek(kategoriTerpopuler(rekap) == 0, "F7 kategori terpopuler = Pemrograman");
    isiRekap(t2, b2, rekap, 2025);
    cek(kategoriTerpopuler(rekap) == -1, "F7 tahun tanpa peminjaman -> tidak ada terpopuler");
    bebaskan(b2); bebaskan(a2); bebaskan(t2);

    cek(simpanData(b, a, t, "uji_tmp_"), "Berkas: simpan data berhasil");
    DaftarBuku b3; DaftarAnggota a3; DaftarTransaksi t3;
    inisialisasi(b3, 1); inisialisasi(a3, 1); inisialisasi(t3, 1);
    bool dimuat = muatData(b3, a3, t3, "uji_tmp_");
    cek(dimuat && b3.n == b.n && a3.n == a.n && t3.n == t.n &&
            totalDendaRekursif(t3.data, t3.n) == 3000 &&
            cariKode(b3, "BK-001")->stok == cariKode(b, "BK-001")->stok,
        "Berkas: muat data identik dengan yang disimpan");
    bebaskan(b3); bebaskan(a3); bebaskan(t3);
    DaftarBuku b4; DaftarAnggota a4; DaftarTransaksi t4;
    inisialisasi(b4, 1); inisialisasi(a4, 1); inisialisasi(t4, 1);
    cek(!muatData(b4, a4, t4, "tidak_ada_"), "Berkas: berkas tidak ada tidak membuat crash");
    bebaskan(b4); bebaskan(a4); bebaskan(t4);
    remove("uji_tmp_buku.txt"); remove("uji_tmp_anggota.txt"); remove("uji_tmp_transaksi.txt");

    bebaskan(b); bebaskan(a); bebaskan(t);
    cek(b.data == nullptr && a.data == nullptr && t.data == nullptr, "Memori: semua array dibebaskan");

    cout << lulus << " lulus, " << gagal << " gagal\n";
    return gagal == 0 ? 0 : 1;
}
