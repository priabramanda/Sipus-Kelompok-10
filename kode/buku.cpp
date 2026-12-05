#include "sipus.h"
#include <iostream>
#include <iomanip>
using namespace std;

extern const string NAMA_KATEGORI[JML_KATEGORI] = {
    "Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"};

void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Buku[kapasitasAwal]();
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

static void perbesar(DaftarBuku& d) {
    int kapBaru = d.kapasitas * 2;
    Buku* baru = new Buku[kapBaru]();
    for (int i = 0; i < d.n; i++) baru[i] = d.data[i];
    delete[] d.data;
    d.data = baru;
    d.kapasitas = kapBaru;
}

Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].kode == kode) return &d.data[i];
    return nullptr;
}

const Buku* cariKode(const DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].kode == kode) return &d.data[i];
    return nullptr;
}

int binarySearchKode(const Buku arr[], int kiri, int kanan,
                     const string& kode) {
    if (kiri > kanan) return -1;
    int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) return tengah;
    if (kode < arr[tengah].kode)
        return binarySearchKode(arr, kiri, tengah - 1, kode);
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

bool judulMengandung(const string& judul, const string& kata) {
    if (kata.empty()) return false;
    return keHurufKecil(judul).find(keHurufKecil(kata)) != string::npos;
}

static const int N_KOL_BUKU = 7;
static const Kolom KOL_BUKU[N_KOL_BUKU] = {
    {"Kode", 6, false},  {"Judul", 26, false}, {"Penulis", 16, false},
    {"Kategori", 11, false}, {"Tahun", 5, true}, {"Stok", 4, true},
    {"Dipinjam", 8, true}};

static void cetakBaris(const Buku& b) {
    string c[N_KOL_BUKU] = {b.kode, b.judul, b.penulis, NAMA_KATEGORI[b.kategori],
                            to_string(b.tahun), to_string(b.stok),
                            to_string(b.totalDipinjam)};
    char stok = b.stok == 0 ? 'r' : (b.stok == 1 ? 'y' : 'g');
    const char gaya[N_KOL_BUKU + 1] = {'a', '-', '-', 'd', '-', stok, '-', '\0'};
    tabelBaris(KOL_BUKU, N_KOL_BUKU, c, gaya);
}

static void cetakKepala(const string& judul) {
    tabelAtas(KOL_BUKU, N_KOL_BUKU, judul);
}

void cariJudul(const DaftarBuku& d, const string& kata) {
    int ketemu = 0;
    for (int i = 0; i < d.n; i++) {
        if (judulMengandung(d.data[i].judul, kata)) {
            if (ketemu == 0) cetakKepala("Hasil Pencarian");
            cetakBaris(d.data[i]);
            ketemu++;
        }
    }
    if (ketemu == 0) {
        pesan(GAYA_PERINGATAN, "Tidak ada judul yang mengandung \"" + kata + "\".");
    } else {
        tabelBawah(KOL_BUKU, N_KOL_BUKU);
        pesan(GAYA_SUKSES, to_string(ketemu) + " buku ditemukan.");
    }
}

void tampilBuku(const DaftarBuku& d) {
    if (d.n == 0) { pesan(GAYA_PERINGATAN, "Belum ada data buku."); return; }
    cetakKepala("Daftar Buku");
    for (int i = 0; i < d.n; i++) cetakBaris(d.data[i]);
    tabelBawah(KOL_BUKU, N_KOL_BUKU);
    pesan(GAYA_INFO, "Total " + to_string(d.n) + " judul (kapasitas array: " +
                         to_string(d.kapasitas) + ")");
}

static bool bukuValid(const Buku& b) {
    return formatKodeBuku(b.kode) && teksValid(b.judul) &&
           teksValid(b.penulis) && b.kategori >= 0 &&
           b.kategori < JML_KATEGORI && b.tahun >= 1900 &&
           b.tahun <= 2100 && b.stok >= 0 && b.totalDipinjam >= 0;
}

bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!bukuValid(b)) return false;
    if (cariKode(d, b.kode) != nullptr) return false;
    if (d.n == d.kapasitas) perbesar(d);
    d.data[d.n++] = b;
    return true;
}

bool ubahBuku(DaftarBuku& d, const string& kode, const Buku& baru) {
    Buku* p = cariKode(d, kode);
    if (p == nullptr) return false;
    Buku x = baru;
    x.kode = kode;
    x.totalDipinjam = p->totalDipinjam;
    if (!bukuValid(x)) return false;
    *p = x;
    return true;
}

bool hapusBuku(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) {
            for (int j = i; j < d.n - 1; j++) d.data[j] = d.data[j + 1];
            d.n--;
            return true;
        }
    }
    return false;
}

bool hapusBuku(DaftarBuku& d, const string& kode, const DaftarTransaksi& t) {
    if (bukuSedangDipinjam(t, kode)) return false;
    return hapusBuku(d, kode);
}

void urutkanKode(DaftarBuku& d) {
    for (int i = 1; i < d.n; i++) {
        Buku kunci = d.data[i];
        int j = i - 1;
        while (j >= 0 && d.data[j].kode > kunci.kode) {
            d.data[j + 1] = d.data[j];
            j--;
        }
        d.data[j + 1] = kunci;
    }
}

static void gabung(Buku* a, Buku* tmp, int kiri, int tengah, int kanan,
                   long& cmp) {
    int i = kiri, j = tengah + 1, k = kiri;
    while (i <= tengah && j <= kanan) {
        cmp++;
        if (keHurufKecil(a[i].judul) <= keHurufKecil(a[j].judul)) tmp[k++] = a[i++];
        else tmp[k++] = a[j++];
    }
    while (i <= tengah) tmp[k++] = a[i++];
    while (j <= kanan) tmp[k++] = a[j++];
    for (int x = kiri; x <= kanan; x++) a[x] = tmp[x];
}

static void mergeSortRek(Buku* a, Buku* tmp, int kiri, int kanan, long& cmp) {
    if (kiri >= kanan) return;
    int tengah = kiri + (kanan - kiri) / 2;
    mergeSortRek(a, tmp, kiri, tengah, cmp);
    mergeSortRek(a, tmp, tengah + 1, kanan, cmp);
    gabung(a, tmp, kiri, tengah, kanan, cmp);
}

long urutkanJudul(DaftarBuku& d) {
    if (d.n < 2) return 0;
    Buku* tmp = new Buku[d.n]();
    long cmp = 0;
    mergeSortRek(d.data, tmp, 0, d.n - 1, cmp);
    delete[] tmp;
    return cmp;
}

long urutkanJudulBubble(DaftarBuku& d) {
    long cmp = 0;
    for (int i = 0; i < d.n - 1; i++) {
        for (int j = 0; j < d.n - 1 - i; j++) {
            cmp++;
            if (keHurufKecil(d.data[j].judul) > keHurufKecil(d.data[j + 1].judul)) {
                Buku t = d.data[j];
                d.data[j] = d.data[j + 1];
                d.data[j + 1] = t;
            }
        }
    }
    return cmp;
}

void urutkanDipinjam(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; i++) {
        int maks = i;
        for (int j = i + 1; j < d.n; j++)
            if (d.data[j].totalDipinjam > d.data[maks].totalDipinjam) maks = j;
        if (maks != i) {
            Buku t = d.data[i];
            d.data[i] = d.data[maks];
            d.data[maks] = t;
        }
    }
}

void bandingkanSort(const DaftarBuku& d) {
    DaftarBuku c1, c2;
    inisialisasi(c1, d.n < 1 ? 1 : d.n);
    inisialisasi(c2, d.n < 1 ? 1 : d.n);
    for (int i = 0; i < d.n; i++) { c1.data[i] = d.data[i]; c2.data[i] = d.data[i]; }
    c1.n = c2.n = d.n;
    long m = urutkanJudul(c1);
    long b = urutkanJudulBubble(c2);
    long mks = m > b ? m : b;
    const int LB = 56;
    kotakAtas(LB, "Perbandingan Pengurutan Judul");
    kotakBaris(warnai('d', "Jumlah perbandingan untuk " + to_string(d.n) + " buku"), LB);
    kotakPemisah(LB);
    kotakBaris(padTampil("Merge sort (rekursif)", 22) + warnai('g', padTampil(batang(m, mks, 20), 20)) +
                   " " + padTampil(to_string(m), 6, true), LB);
    kotakBaris(padTampil("Bubble sort", 22) + warnai('r', padTampil(batang(b, mks, 20), 20)) +
                   " " + padTampil(to_string(b), 6, true), LB);
    kotakBawah(LB);
    bebaskan(c1);
    bebaskan(c2);
}
