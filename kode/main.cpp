#include <iostream>
#include <sstream>
#include <cctype>
#include "sipus.h"
using namespace std;

struct InputHabis {};

static const int LEBAR = 66;

static string trim(const string& s) {
    size_t a = 0, b = s.size();
    while (a < b && isspace((unsigned char)s[a])) a++;
    while (b > a && isspace((unsigned char)s[b - 1])) b--;
    return s.substr(a, b - a);
}

static string bacaBaris(const string& label, const string& petunjuk = "") {
    cetakPrompt(label, petunjuk);
    string s;
    if (!getline(cin, s)) throw InputHabis();
    return trim(s);
}

static int bacaInt(const string& label, int lo, int hi, const string& petunjuk = "") {
    while (true) {
        string s = bacaBaris(label, petunjuk);
        bool ok = !s.empty() && s.size() <= 9;
        for (size_t i = 0; i < s.size(); i++)
            if (!isdigit((unsigned char)s[i])) ok = false;
        if (ok) {
            int v = stoi(s);
            if (v >= lo && v <= hi) return v;
        }
        pesan(GAYA_GALAT, "Masukan tidak valid. Masukkan angka " + to_string(lo) +
                              " s.d. " + to_string(hi) + ".");
    }
}

static string bacaTeks(const string& label) {
    while (true) {
        string s = bacaBaris(label);
        if (teksValid(s)) return s;
        pesan(GAYA_GALAT, "Teks tidak boleh kosong dan tidak boleh mengandung karakter '|'.");
    }
}

static string bacaKodeBuku(const string& label) {
    while (true) {
        string s = keHurufBesar(bacaBaris(label, "BK-xxx"));
        if (formatKodeBuku(s)) return s;
        pesan(GAYA_GALAT, "Format salah. Gunakan BK-xxx (contoh: BK-001).");
    }
}

static string bacaIdAnggota(const string& label) {
    while (true) {
        string s = keHurufBesar(bacaBaris(label, "AG-xxx"));
        if (formatIdAnggota(s)) return s;
        pesan(GAYA_GALAT, "Format salah. Gunakan AG-xxx (contoh: AG-007).");
    }
}

static Tanggal bacaTanggal(const string& label) {
    while (true) {
        string s = bacaBaris(label, "d m yyyy");
        for (size_t i = 0; i < s.size(); i++)
            if (s[i] == '/' || s[i] == '-') s[i] = ' ';
        istringstream in(s);
        Tanggal t;
        string sisa;
        if ((in >> t.hari >> t.bulan >> t.tahun) && !(in >> sisa) && tanggalValid(t))
            return t;
        pesan(GAYA_GALAT, "Tanggal tidak valid. Format: hari bulan tahun (contoh: 3 11 2026).");
    }
}

static void kepalaMenu(const string& judul, const string& isi) {
    cout << "\n";
    kotakAtas(LEBAR, judul);
    kotakBaris(isi, LEBAR);
    kotakBawah(LEBAR);
}

static void tampilKategori() {
    string s;
    for (int i = 0; i < JML_KATEGORI; i++) s += itemMenu(i + 1, NAMA_KATEGORI[i]) + "  ";
    cout << "  " << s << "\n";
}

static void barisInfo(const string& label, const string& nilai) {
    kotakBaris(warnai('d', padTampil(label, 16)) + nilai, 48);
}

static void menuBuku(DaftarBuku& b, const DaftarTransaksi& t) {
    int p;
    do {
        kepalaMenu("Kelola Buku", itemMenu(1, "Tambah") + "   " + itemMenu(2, "Ubah") + "   " +
                                      itemMenu(3, "Hapus") + "   " + itemMenu(4, "Tampilkan") +
                                      "   " + itemMenu(0, "Kembali"));
        p = bacaInt("Pilihan", 0, 4);
        if (p == 1) {
            Buku x;
            x.kode = bacaKodeBuku("Kode buku");
            if (cariKode(b, x.kode) != nullptr) { pesan(GAYA_GALAT, "Gagal: kode sudah digunakan."); continue; }
            x.judul = bacaTeks("Judul");
            x.penulis = bacaTeks("Penulis");
            tampilKategori();
            x.kategori = bacaInt("Kategori", 1, JML_KATEGORI, "1-5") - 1;
            x.tahun = bacaInt("Tahun terbit", 1900, 2100);
            x.stok = bacaInt("Stok", 0, 1000);
            x.totalDipinjam = 0;
            if (tambahBuku(b, x)) pesan(GAYA_SUKSES, "Buku berhasil ditambahkan.");
            else pesan(GAYA_GALAT, "Gagal menambah buku.");
        } else if (p == 2) {
            string kode = bacaKodeBuku("Kode buku diubah");
            const Buku* lama = cariKode(b, kode);
            if (lama == nullptr) { pesan(GAYA_GALAT, "Buku tidak ditemukan."); continue; }
            pesan(GAYA_INFO, "Mengubah: " + lama->judul);
            Buku x = *lama;
            x.judul = bacaTeks("Judul baru");
            x.penulis = bacaTeks("Penulis baru");
            tampilKategori();
            x.kategori = bacaInt("Kategori", 1, JML_KATEGORI, "1-5") - 1;
            x.tahun = bacaInt("Tahun terbit", 1900, 2100);
            x.stok = bacaInt("Stok", 0, 1000);
            if (ubahBuku(b, kode, x)) pesan(GAYA_SUKSES, "Data buku diperbarui.");
            else pesan(GAYA_GALAT, "Gagal mengubah buku.");
        } else if (p == 3) {
            string kode = bacaKodeBuku("Kode buku dihapus");
            if (cariKode(b, kode) == nullptr) pesan(GAYA_GALAT, "Buku tidak ditemukan.");
            else if (bukuSedangDipinjam(t, kode)) pesan(GAYA_GALAT, "Ditolak: buku masih dipinjam, tidak boleh dihapus.");
            else if (hapusBuku(b, kode, t)) pesan(GAYA_SUKSES, "Buku dihapus.");
            else pesan(GAYA_GALAT, "Gagal menghapus.");
        } else if (p == 4) {
            tampilBuku(b);
        }
    } while (p != 0);
}

static void menuAnggota(DaftarAnggota& a) {
    int p;
    do {
        kepalaMenu("Kelola Anggota", itemMenu(1, "Tambah") + "   " + itemMenu(2, "Ubah") + "   " +
                                         itemMenu(3, "Tampilkan") + "   " + itemMenu(0, "Kembali"));
        p = bacaInt("Pilihan", 0, 3);
        if (p == 1) {
            Anggota x;
            x.id = bacaIdAnggota("ID anggota");
            if (cariAnggota(a, x.id) != nullptr) { pesan(GAYA_GALAT, "Gagal: ID sudah digunakan."); continue; }
            x.nama = bacaTeks("Nama");
            x.prodi = bacaTeks("Prodi");
            x.sedangPinjam = 0;
            if (tambahAnggota(a, x)) pesan(GAYA_SUKSES, "Anggota berhasil ditambahkan.");
            else pesan(GAYA_GALAT, "Gagal menambah anggota.");
        } else if (p == 2) {
            string id = bacaIdAnggota("ID anggota diubah");
            if (cariAnggota(a, id) == nullptr) { pesan(GAYA_GALAT, "Anggota tidak ditemukan."); continue; }
            string nama = bacaTeks("Nama baru");
            string prodi = bacaTeks("Prodi baru");
            if (ubahAnggota(a, id, nama, prodi)) pesan(GAYA_SUKSES, "Data anggota diperbarui.");
            else pesan(GAYA_GALAT, "Gagal mengubah.");
        } else if (p == 3) {
            tampilAnggota(a);
        }
    } while (p != 0);
}

static void menuDaftarBuku(DaftarBuku& b) {
    cout << "\n";
    kotakAtas(LEBAR, "Daftar Buku : urutkan berdasarkan");
    kotakBaris(itemMenu(0, "Tanpa pengurutan"), LEBAR);
    kotakBaris(itemMenu(1, "Kode") + warnai('d', "  (insertion sort)"), LEBAR);
    kotakBaris(itemMenu(2, "Judul") + warnai('d', "  (merge sort rekursif)"), LEBAR);
    kotakBaris(itemMenu(3, "Paling sering dipinjam") + warnai('d', "  (selection sort)"), LEBAR);
    kotakBaris(itemMenu(4, "Bandingkan merge sort vs bubble sort"), LEBAR);
    kotakBawah(LEBAR);
    int p = bacaInt("Pilihan", 0, 4);
    if (p == 1) urutkanKode(b);
    else if (p == 2) pesan(GAYA_SUKSES, "Merge sort selesai (" + to_string(urutkanJudul(b)) + " perbandingan)");
    else if (p == 3) urutkanDipinjam(b);
    else if (p == 4) { bandingkanSort(b); return; }
    tampilBuku(b);
}

static void menuPinjam(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a) {
    kepalaMenu("Pinjam Buku", warnai('d', "Maksimal " + to_string(MAKS_PINJAM) + " buku per anggota, lama " +
                                              to_string(LAMA_PINJAM) + " hari"));
    if (a.n == 0) { pesan(GAYA_PERINGATAN, "Belum ada anggota. Tambahkan anggota dulu di menu Kelola Anggota."); return; }
    if (b.n == 0) { pesan(GAYA_PERINGATAN, "Belum ada buku. Tambahkan buku dulu di menu Kelola Buku."); return; }
    tampilAnggota(a);
    cout << "\n";
    tampilBuku(b);
    pesan(GAYA_INFO, "Pilih anggota dengan kuota belum penuh dan buku dengan stok lebih dari 0.");
    cout << "\n";
    string id = bacaIdAnggota("ID anggota");
    string kode = bacaKodeBuku("Kode buku");
    Tanggal tgl = bacaTanggal("Tanggal pinjam");
    string msg;
    if (pinjamBuku(t, b, a, id, kode, tgl, &msg)) {
        const Buku* bk = cariKode(b, kode);
        cout << "\n";
        kotakAtas(48, "Peminjaman Berhasil");
        barisInfo("No. transaksi", warnai('k', to_string(t.data[t.n - 1].nomor)));
        barisInfo("Anggota", id);
        barisInfo("Buku", kode + (bk ? "  " + potongTeks(bk->judul, 20) : string()));
        barisInfo("Tanggal pinjam", tanggalKeString(tgl));
        barisInfo("Batas kembali", warnai('y', tanggalKeString(tambahHari(tgl, LAMA_PINJAM))) +
                                       warnai('d', " (" + to_string(LAMA_PINJAM) + " hari)"));
        kotakBawah(48);
    } else {
        pesan(GAYA_GALAT, "Peminjaman ditolak: " + msg);
    }
}

static void menuKembali(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a) {
    kepalaMenu("Kembalikan Buku", warnai('d', "Denda " + rupiah(DENDA_HARIAN) + " per hari keterlambatan"));
    if (tampilTransaksiAktif(t) == 0) { pesan(GAYA_PERINGATAN, "Tidak ada buku yang sedang dipinjam."); return; }
    int nomor = bacaInt("Nomor transaksi", 1, 999999);
    Tanggal tgl = bacaTanggal("Tanggal kembali");
    int telat = 0, denda = 0;
    string msg;
    if (kembalikanBuku(t, b, a, nomor, tgl, telat, denda, &msg)) {
        cout << "\n";
        kotakAtas(48, "Pengembalian Berhasil");
        barisInfo("No. transaksi", warnai('k', to_string(nomor)));
        barisInfo("Tanggal kembali", tanggalKeString(tgl));
        if (telat > 0) {
            barisInfo("Keterlambatan", warnai('y', to_string(telat) + " hari"));
            barisInfo("Denda", warnai('r', rupiah(denda)));
        } else {
            barisInfo("Status", warnai('g', "Tepat waktu, tanpa denda"));
        }
        kotakBawah(48);
    } else {
        pesan(GAYA_GALAT, "Pengembalian ditolak: " + msg);
    }
}

static void menuCari(DaftarBuku& b) {
    kepalaMenu("Cari Buku", itemMenu(1, "Potongan judul") + "   " +
                                itemMenu(2, "Kode (binary search)"));
    int p = bacaInt("Pilihan", 1, 2);
    if (p == 1) {
        cariJudul(b, bacaTeks("Kata kunci judul"));
    } else {
        string kode = bacaKodeBuku("Kode buku");
        urutkanKode(b);
        int pos = binarySearchKode(b.data, 0, b.n - 1, kode);
        if (pos < 0) pesan(GAYA_GALAT, "Buku dengan kode " + kode + " tidak ditemukan.");
        else {
            pesan(GAYA_SUKSES, "Ditemukan pada indeks " + to_string(pos) + " (data diurutkan menurut kode):");
            DaftarBuku satu = {&b.data[pos], 1, 1};
            tampilBuku(satu);
        }
    }
}

static void menuLaporan(const DaftarTransaksi& t, const DaftarBuku& b) {
    kepalaMenu("Laporan Bulanan", warnai('d', "Rekap peminjaman per kategori dan bulan"));
    int tahun = bacaInt("Tahun laporan", 1900, 2100, "mis. 2026");
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(t, b, rekap, tahun);
    cout << "\n  " << warnai('h', "REKAP PEMINJAMAN " + to_string(tahun)) << "\n";
    tampilRekap(rekap, NAMA_KATEGORI);
}

static void menuDenda(const DaftarTransaksi& t) {
    kepalaMenu("Denda & Riwayat Anggota", warnai('d', "Total denda seluruh transaksi dan riwayat per anggota"));
    pesan(GAYA_PERINGATAN, "Total denda seluruh transaksi: " + rupiah(totalDendaRekursif(t.data, t.n)));
    string id = keHurufBesar(bacaBaris("ID anggota", "Enter = batal"));
    if (id.empty()) return;
    if (!formatIdAnggota(id)) { pesan(GAYA_GALAT, "Format ID salah."); return; }
    tampilRiwayat(t.data, t.n, id);
}

static void tampilMenuUtama(const DaftarBuku& b, const DaftarAnggota& a, const DaftarTransaksi& t) {
    int aktif = 0;
    for (int i = 0; i < t.n; i++)
        if (!t.data[i].selesai) aktif++;
    string sep = warnai('d', tampilanUnicode() ? "  \xC2\xB7  " : "  |  ");
    string stat = warnai('d', "Buku ") + warnai('h', to_string(b.n)) + sep +
                  warnai('d', "Anggota ") + warnai('h', to_string(a.n)) + sep +
                  warnai('d', "Dipinjam ") + warnai('h', to_string(aktif)) + sep +
                  warnai('d', "Denda ") + warnai('y', rupiah(totalDendaRekursif(t.data, t.n)));
    const char* kiri[5] = {"Kelola Buku", "Kelola Anggota", "Daftar Buku", "Pinjam Buku", "Kembalikan Buku"};
    const char* kanan[5] = {"Cari Buku", "Laporan Bulanan", "Simpan Data", "Denda & Riwayat", "Keluar"};

    cout << "\n";
    kotakAtas(LEBAR);
    kotakBaris(warnai('h', "S i P u s") + warnai('d', "   Sistem Peminjaman Perpustakaan Mini"), LEBAR);
    kotakPemisah(LEBAR);
    kotakBaris(stat, LEBAR);
    kotakPemisah(LEBAR);
    for (int i = 0; i < 5; i++) {
        int nk = (i < 4) ? i + 6 : 0;
        kotakBaris(padTampil(itemMenu(i + 1, kiri[i]), 32) + itemMenu(nk, kanan[i]), LEBAR);
    }
    kotakBawah(LEBAR);
}

int main() {
    aktifkanWarna();
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;
    inisialisasi(buku, 4);
    inisialisasi(anggota, 4);
    inisialisasi(transaksi, 4);

    if (muatData(buku, anggota, transaksi))
        pesan(GAYA_SUKSES, "Data dimuat dari berkas (" + to_string(buku.n) + " buku, " +
                               to_string(anggota.n) + " anggota, " + to_string(transaksi.n) + " transaksi).");

    try {
        int pilihan;
        do {
            tampilMenuUtama(buku, anggota, transaksi);
            pilihan = bacaInt("Pilihan", 0, 9);
            switch (pilihan) {
                case 1: menuBuku(buku, transaksi); break;
                case 2: menuAnggota(anggota); break;
                case 3: menuDaftarBuku(buku); break;
                case 4: menuPinjam(transaksi, buku, anggota); break;
                case 5: menuKembali(transaksi, buku, anggota); break;
                case 6: menuCari(buku); break;
                case 7: menuLaporan(transaksi, buku); break;
                case 8:
                    if (simpanData(buku, anggota, transaksi)) pesan(GAYA_SUKSES, "Data tersimpan.");
                    else pesan(GAYA_GALAT, "Gagal menyimpan data.");
                    break;
                case 9: menuDenda(transaksi); break;
                default: break;
            }
        } while (pilihan != 0);
    } catch (const InputHabis&) {
        cout << "\n";
        pesan(GAYA_PERINGATAN, "Masukan berakhir.");
    }

    if (simpanData(buku, anggota, transaksi)) pesan(GAYA_SUKSES, "Data disimpan. Sampai jumpa!");
    cout << "\n";
    bebaskan(buku);
    bebaskan(anggota);
    bebaskan(transaksi);
    matikanWarna();
    return 0;
}
