#include "sipus.h"
#include <iostream>
using namespace std;

void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN], int tahun) {
    for (int i = 0; i < JML_KATEGORI; i++)
        for (int j = 0; j < JML_BULAN; j++) rekap[i][j] = 0;

    for (int k = 0; k < t.n; k++) {
        const Transaksi& x = t.data[k];
        if (tahun != 0 && x.tglPinjam.tahun != tahun) continue;
        const Buku* bk = cariKode(b, x.kodeBuku);
        if (bk == nullptr) continue;
        int bln = x.tglPinjam.bulan - 1;
        if (bln >= 0 && bln < JML_BULAN) rekap[bk->kategori][bln]++;
    }
}

int kategoriTerpopuler(const int rekap[][JML_BULAN]) {
    int terbaik = -1, maks = 0;
    for (int i = 0; i < JML_KATEGORI; i++) {
        int jml = 0;
        for (int j = 0; j < JML_BULAN; j++) jml += rekap[i][j];
        if (jml > maks) { maks = jml; terbaik = i; }
    }
    return terbaik;
}

void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[]) {
    static const char* BLN[JML_BULAN] = {"Jan","Feb","Mar","Apr","Mei","Jun",
                                         "Jul","Agu","Sep","Okt","Nov","Des"};
    const int N = 1 + JML_BULAN + 1;
    Kolom kol[N];
    kol[0] = {"Kategori", 12, false};
    for (int j = 0; j < JML_BULAN; j++) kol[j + 1] = {BLN[j], 3, true};
    kol[N - 1] = {"Total", 5, true};

    int totKol[JML_BULAN] = {0};
    int totBar[JML_KATEGORI] = {0};
    int totAll = 0, maks = 0;
    for (int i = 0; i < JML_KATEGORI; i++)
        for (int j = 0; j < JML_BULAN; j++) {
            totBar[i] += rekap[i][j];
            totKol[j] += rekap[i][j];
            totAll += rekap[i][j];
            if (rekap[i][j] > maks) maks = rekap[i][j];
        }

    tabelAtas(kol, N, "Kategori per Bulan");
    for (int i = 0; i < JML_KATEGORI; i++) {
        string c[N];
        char gaya[N + 1];
        c[0] = namaKategori[i]; gaya[0] = 'a';
        for (int j = 0; j < JML_BULAN; j++) {
            c[j + 1] = rekap[i][j] == 0 ? string(".") : to_string(rekap[i][j]);
            gaya[j + 1] = rekap[i][j] == 0 ? 'd' : (rekap[i][j] == maks ? 'y' : 'g');
        }
        c[N - 1] = to_string(totBar[i]); gaya[N - 1] = 'h'; gaya[N] = '\0';
        tabelBaris(kol, N, c, gaya);
    }
    tabelPemisah(kol, N);
    string tot[N];
    char gt[N + 1];
    tot[0] = "Total"; gt[0] = 'h';
    for (int j = 0; j < JML_BULAN; j++) { tot[j + 1] = to_string(totKol[j]); gt[j + 1] = 'h'; }
    tot[N - 1] = to_string(totAll); gt[N - 1] = 'y'; gt[N] = '\0';
    tabelBaris(kol, N, tot, gt);
    tabelBawah(kol, N);

    if (totAll > 0) {
        cout << "\n  " << warnai('h', "Peminjaman per kategori") << "\n";
        for (int i = 0; i < JML_KATEGORI; i++)
            cout << "  " << padTampil(namaKategori[i], 13)
                 << warnai('a', padTampil(batang(totBar[i], totAll, 24), 24)) << " "
                 << totBar[i] << "\n";
        cout << "\n";
    }

    int p = kategoriTerpopuler(rekap);
    if (p >= 0) pesan(GAYA_SUKSES, "Kategori terpopuler: " + namaKategori[p]);
    else pesan(GAYA_PERINGATAN, "Kategori terpopuler: - (belum ada peminjaman)");
}
