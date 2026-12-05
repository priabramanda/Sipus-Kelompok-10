#include "sipus.h"
#include <iostream>
#include <iomanip>
using namespace std;

void inisialisasi(DaftarTransaksi& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Transaksi[kapasitasAwal]();
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarTransaksi& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

static void perbesar(DaftarTransaksi& d) {
    int kapBaru = d.kapasitas * 2;
    Transaksi* baru = new Transaksi[kapBaru]();
    for (int i = 0; i < d.n; i++) baru[i] = d.data[i];
    delete[] d.data;
    d.data = baru;
    d.kapasitas = kapBaru;
}

bool tambahTransaksi(DaftarTransaksi& d, const Transaksi& x) {
    if (d.n == d.kapasitas) perbesar(d);
    d.data[d.n++] = x;
    return true;
}

static void isiPesan(string* p, const string& s) { if (p) *p = s; }

bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk,
                const Tanggal& tgl, string* pesan) {
    if (!tanggalValid(tgl)) { isiPesan(pesan, "Tanggal tidak valid."); return false; }
    Anggota* ag = cariAnggota(a, idAg);
    if (ag == nullptr) { isiPesan(pesan, "Anggota " + idAg + " tidak ditemukan."); return false; }
    Buku* bk = cariKode(b, kodeBk);
    if (bk == nullptr) { isiPesan(pesan, "Buku " + kodeBk + " tidak ditemukan."); return false; }
    if (ag->sedangPinjam >= MAKS_PINJAM) {
        isiPesan(pesan, "Batas " + to_string(MAKS_PINJAM) + " buku per anggota sudah tercapai.");
        return false;
    }
    if (bk->stok <= 0) { isiPesan(pesan, "Stok buku habis."); return false; }

    Transaksi x;
    x.nomor = (t.n == 0) ? 1 : t.data[t.n - 1].nomor + 1;
    x.idAnggota = idAg;
    x.kodeBuku = kodeBk;
    x.tglPinjam = tgl;
    x.tglKembali = Tanggal{0, 0, 0};
    x.selesai = false;
    x.denda = 0;
    tambahTransaksi(t, x);

    bk->stok--;
    bk->totalDipinjam++;
    ag->sedangPinjam++;
    return true;
}

bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl, int& hariTerlambat,
                    int& denda, string* pesan) {
    hariTerlambat = 0;
    denda = 0;
    if (!tanggalValid(tgl)) { isiPesan(pesan, "Tanggal tidak valid."); return false; }
    Transaksi* x = nullptr;
    for (int i = 0; i < t.n; i++)
        if (t.data[i].nomor == nomor) { x = &t.data[i]; break; }
    if (x == nullptr) { isiPesan(pesan, "Nomor transaksi tidak ditemukan."); return false; }
    if (x->selesai) { isiPesan(pesan, "Transaksi sudah selesai (buku sudah dikembalikan)."); return false; }
    int lama = selisihHari(x->tglPinjam, tgl);
    if (lama < 0) { isiPesan(pesan, "Tanggal kembali lebih awal dari tanggal pinjam."); return false; }

    hariTerlambat = lama > LAMA_PINJAM ? lama - LAMA_PINJAM : 0;
    denda = hariTerlambat * DENDA_HARIAN;
    x->tglKembali = tgl;
    x->selesai = true;
    x->denda = denda;

    Buku* bk = cariKode(b, x->kodeBuku);
    if (bk != nullptr) bk->stok++;
    Anggota* ag = cariAnggota(a, x->idAnggota);
    if (ag != nullptr && ag->sedangPinjam > 0) ag->sedangPinjam--;
    return true;
}

bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl) {
    int telat, denda;
    return kembalikanBuku(t, b, a, nomor, tgl, telat, denda, nullptr);
}

bool bukuSedangDipinjam(const DaftarTransaksi& t, const string& kode) {
    for (int i = 0; i < t.n; i++)
        if (t.data[i].kodeBuku == kode && !t.data[i].selesai) return true;
    return false;
}

int tampilTransaksiAktif(const DaftarTransaksi& t) {
    static const int N = 5;
    static const Kolom kol[N] = {{"No", 4, true}, {"Anggota", 7, false}, {"Buku", 7, false},
                                 {"Tgl pinjam", 10, false}, {"Batas kembali", 13, false}};
    int jml = 0;
    for (int i = 0; i < t.n; i++) {
        const Transaksi& x = t.data[i];
        if (x.selesai) continue;
        if (jml == 0) tabelAtas(kol, N, "Sedang Dipinjam");
        string c[N] = {to_string(x.nomor), x.idAnggota, x.kodeBuku, tanggalKeString(x.tglPinjam),
                       tanggalKeString(tambahHari(x.tglPinjam, LAMA_PINJAM))};
        tabelBaris(kol, N, c, "-aa-y");
        jml++;
    }
    if (jml > 0) tabelBawah(kol, N);
    return jml;
}

int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n <= 0) return 0;
    return arr[n - 1].denda + totalDendaRekursif(arr, n - 1);
}

static const int N_KOL_RIWAYAT = 5;
static const Kolom KOL_RIWAYAT[N_KOL_RIWAYAT] = {
    {"No", 4, true}, {"Buku", 7, false}, {"Pinjam", 10, false},
    {"Kembali", 10, false}, {"Denda", 10, true}};

int riwayatAnggota(const Transaksi arr[], int n, const string& id, bool cetak) {
    if (n <= 0) return 0;
    int sebelum = riwayatAnggota(arr, n - 1, id, cetak);
    const Transaksi& x = arr[n - 1];
    if (x.idAnggota != id) return sebelum;
    if (cetak) {
        const int N = N_KOL_RIWAYAT;
        const Kolom* kol = KOL_RIWAYAT;
        if (sebelum == 0) tabelAtas(kol, N, "Riwayat " + id);
        string c[N] = {to_string(x.nomor), x.kodeBuku, tanggalKeString(x.tglPinjam),
                       x.selesai ? tanggalKeString(x.tglKembali) : string("(dipinjam)"),
                       x.denda > 0 ? rupiah(x.denda) : string("-")};
        const char gaya[N + 1] = {'a', 'a', '-', x.selesai ? '-' : 'y', x.denda > 0 ? 'r' : 'd', '\0'};
        tabelBaris(kol, N, c, gaya);
    }
    return sebelum + 1;
}

void tampilRiwayat(const Transaksi arr[], int n, const string& id) {
    int jml = riwayatAnggota(arr, n, id);
    if (jml == 0) {
        pesan(GAYA_PERINGATAN, "Tidak ada transaksi untuk " + id + ".");
        return;
    }
    tabelBawah(KOL_RIWAYAT, N_KOL_RIWAYAT);
    pesan(GAYA_INFO, to_string(jml) + " transaksi.");
}
