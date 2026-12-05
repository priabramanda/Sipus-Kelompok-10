#include "sipus.h"
#include <fstream>
#include <stdexcept>
using namespace std;

static bool keInt(const string& s, int& out) {
    try {
        size_t pos = 0;
        out = stoi(s, &pos);
        return pos == s.size();
    } catch (const exception&) {
        return false;
    }
}

static int pisah(const string& baris, string f[], int maks) {
    int n = 0;
    string cur;
    for (size_t i = 0; i < baris.size(); i++) {
        if (baris[i] == '|') {
            if (n < maks) f[n] = cur;
            n++;
            cur.clear();
        } else cur += baris[i];
    }
    if (n < maks) f[n] = cur;
    return n + 1;
}

bool simpanData(const DaftarBuku& b, const DaftarAnggota& a,
                const DaftarTransaksi& t, const string& awalan) {
    ofstream fb(awalan + "buku.txt"), fa(awalan + "anggota.txt"),
             ft(awalan + "transaksi.txt");
    if (!fb || !fa || !ft) return false;
    for (int i = 0; i < b.n; i++) {
        const Buku& x = b.data[i];
        fb << x.kode << '|' << x.judul << '|' << x.penulis << '|' << x.kategori
           << '|' << x.tahun << '|' << x.stok << '|' << x.totalDipinjam << '\n';
    }
    for (int i = 0; i < a.n; i++) {
        const Anggota& x = a.data[i];
        fa << x.id << '|' << x.nama << '|' << x.prodi << '|' << x.sedangPinjam << '\n';
    }
    for (int i = 0; i < t.n; i++) {
        const Transaksi& x = t.data[i];
        ft << x.nomor << '|' << x.idAnggota << '|' << x.kodeBuku << '|'
           << x.tglPinjam.hari << '|' << x.tglPinjam.bulan << '|' << x.tglPinjam.tahun << '|'
           << x.tglKembali.hari << '|' << x.tglKembali.bulan << '|' << x.tglKembali.tahun << '|'
           << (x.selesai ? 1 : 0) << '|' << x.denda << '\n';
    }
    return fb.good() && fa.good() && ft.good();
}

bool muatData(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t,
              const string& awalan) {
    bool adaBerkas = false;
    string baris, f[12];

    ifstream fb(awalan + "buku.txt");
    if (fb) {
        adaBerkas = true;
        while (getline(fb, baris)) {
            if (pisah(baris, f, 12) != 7) continue;
            Buku x;
            x.kode = f[0]; x.judul = f[1]; x.penulis = f[2];
            if (!keInt(f[3], x.kategori) || !keInt(f[4], x.tahun) ||
                !keInt(f[5], x.stok) || !keInt(f[6], x.totalDipinjam)) continue;
            tambahBuku(b, x);
        }
    }
    ifstream fa(awalan + "anggota.txt");
    if (fa) {
        adaBerkas = true;
        while (getline(fa, baris)) {
            if (pisah(baris, f, 12) != 4) continue;
            Anggota x;
            x.id = f[0]; x.nama = f[1]; x.prodi = f[2];
            if (!keInt(f[3], x.sedangPinjam)) continue;
            tambahAnggota(a, x);
        }
    }
    ifstream ft(awalan + "transaksi.txt");
    if (ft) {
        adaBerkas = true;
        while (getline(ft, baris)) {
            if (pisah(baris, f, 12) != 11) continue;
            Transaksi x;
            int sel;
            x.idAnggota = f[1]; x.kodeBuku = f[2];
            if (!keInt(f[0], x.nomor) || !keInt(f[3], x.tglPinjam.hari) ||
                !keInt(f[4], x.tglPinjam.bulan) || !keInt(f[5], x.tglPinjam.tahun) ||
                !keInt(f[6], x.tglKembali.hari) || !keInt(f[7], x.tglKembali.bulan) ||
                !keInt(f[8], x.tglKembali.tahun) || !keInt(f[9], sel) ||
                !keInt(f[10], x.denda)) continue;
            x.selesai = (sel == 1);
            tambahTransaksi(t, x);
        }
    }
    return adaBerkas;
}
