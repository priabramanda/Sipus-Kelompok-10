#include "sipus.h"
#include <iostream>
#include <iomanip>
using namespace std;

void inisialisasi(DaftarAnggota& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Anggota[kapasitasAwal]();
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarAnggota& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

static void perbesar(DaftarAnggota& d) {
    int kapBaru = d.kapasitas * 2;
    Anggota* baru = new Anggota[kapBaru]();
    for (int i = 0; i < d.n; i++) baru[i] = d.data[i];
    delete[] d.data;
    d.data = baru;
    d.kapasitas = kapBaru;
}

Anggota* cariAnggota(DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].id == id) return &d.data[i];
    return nullptr;
}

bool tambahAnggota(DaftarAnggota& d, const Anggota& a) {
    if (!formatIdAnggota(a.id) || !teksValid(a.nama) || !teksValid(a.prodi)) return false;
    if (a.sedangPinjam < 0 || a.sedangPinjam > MAKS_PINJAM) return false;
    if (cariAnggota(d, a.id) != nullptr) return false;
    if (d.n == d.kapasitas) perbesar(d);
    d.data[d.n++] = a;
    return true;
}

bool ubahAnggota(DaftarAnggota& d, const string& id,
                 const string& namaBaru, const string& prodiBaru) {
    Anggota* p = cariAnggota(d, id);
    if (p == nullptr || !teksValid(namaBaru) || !teksValid(prodiBaru)) return false;
    p->nama = namaBaru;
    p->prodi = prodiBaru;
    return true;
}

void tampilAnggota(const DaftarAnggota& d) {
    if (d.n == 0) { pesan(GAYA_PERINGATAN, "Belum ada data anggota."); return; }
    static const int N = 4;
    static const Kolom kol[N] = {{"ID", 6, false}, {"Nama", 26, false},
                                 {"Prodi", 22, false}, {"Dipinjam", 8, true}};
    tabelAtas(kol, N, "Daftar Anggota");
    for (int i = 0; i < d.n; i++) {
        const Anggota& a = d.data[i];
        string c[N] = {a.id, a.nama, a.prodi,
                       to_string(a.sedangPinjam) + "/" + to_string(MAKS_PINJAM)};
        char pj = a.sedangPinjam >= MAKS_PINJAM ? 'y' : (a.sedangPinjam == 0 ? 'd' : 'g');
        const char gaya[N + 1] = {'a', '-', '-', pj, '\0'};
        tabelBaris(kol, N, c, gaya);
    }
    tabelBawah(kol, N);
    pesan(GAYA_INFO, "Total " + to_string(d.n) + " anggota (kapasitas array: " +
                         to_string(d.kapasitas) + ")");
}

