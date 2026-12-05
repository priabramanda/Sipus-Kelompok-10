#ifndef SIPUS_H
#define SIPUS_H
#include <string>
using namespace std;

const int JML_KATEGORI = 5;
const int JML_BULAN = 12;
const int MAKS_PINJAM = 3;
const int DENDA_HARIAN = 1000;
const int LAMA_PINJAM = 7;

extern const string NAMA_KATEGORI[JML_KATEGORI];

struct Tanggal {
    int hari, bulan, tahun;
};

struct Buku {
    string kode;
    string judul;
    string penulis;
    int kategori;
    int tahun;
    int stok;
    int totalDipinjam;
};

struct Anggota {
    string id;
    string nama;
    string prodi;
    int sedangPinjam;
};

struct Transaksi {
    int nomor;
    string idAnggota;
    string kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali;
    bool selesai;
    int denda;
};

struct DaftarBuku {
    Buku* data; int n, kapasitas;
};
struct DaftarAnggota {
    Anggota* data; int n, kapasitas;
};
struct DaftarTransaksi {
    Transaksi* data; int n, kapasitas;
};

string keHurufKecil(const string& s);
string keHurufBesar(const string& s);
bool teksValid(const string& s);
bool formatKodeBuku(const string& k);
bool formatIdAnggota(const string& id);
bool tanggalValid(const Tanggal& t);
int selisihHari(const Tanggal& awal, const Tanggal& akhir);
Tanggal tambahHari(const Tanggal& t, int hari);
string tanggalKeString(const Tanggal& t);

void aktifkanWarna();
void matikanWarna();
bool tampilanUnicode();

enum Gaya { GAYA_SUKSES, GAYA_GALAT, GAYA_INFO, GAYA_PERINGATAN };

string warnai(char gaya, const string& s);
int lebarTampil(const string& s);
string padTampil(const string& s, int lebar, bool kanan = false);
string potongTeks(const string& s, int lebar);
string rupiah(long n);
string batang(long nilai, long maks, int lebar);
string itemMenu(int no, const string& label);

void pesan(Gaya g, const string& teks);
void cetakPrompt(const string& label, const string& petunjuk = "");

void kotakAtas(int lebar, const string& judul = "");
void kotakBaris(const string& isi, int lebar);
void kotakPemisah(int lebar);
void kotakBawah(int lebar);

struct Kolom { const char* judul; int lebar; bool kanan; };
void tabelAtas(const Kolom k[], int n, const string& judul = "");
void tabelBaris(const Kolom k[], int n, const string isi[], const char* gaya = nullptr);
void tabelPemisah(const Kolom k[], int n);
void tabelBawah(const Kolom k[], int n);

void inisialisasi(DaftarBuku& d, int kapasitasAwal);
void bebaskan(DaftarBuku& d);
bool tambahBuku(DaftarBuku& d, const Buku& b);
bool ubahBuku(DaftarBuku& d, const string& kode, const Buku& baru);
bool hapusBuku(DaftarBuku& d, const string& kode);
bool hapusBuku(DaftarBuku& d, const string& kode,
               const DaftarTransaksi& t);
Buku* cariKode(DaftarBuku& d, const string& kode);
const Buku* cariKode(const DaftarBuku& d, const string& kode);
bool judulMengandung(const string& judul, const string& kata);
void cariJudul(const DaftarBuku& d, const string& kata);
void tampilBuku(const DaftarBuku& d);
void urutkanKode(DaftarBuku& d);
long urutkanJudul(DaftarBuku& d);
long urutkanJudulBubble(DaftarBuku& d);
void urutkanDipinjam(DaftarBuku& d);
void bandingkanSort(const DaftarBuku& d);
int binarySearchKode(const Buku arr[], int kiri,
                     int kanan, const string& kode);

void inisialisasi(DaftarAnggota& d, int kapasitasAwal);
void bebaskan(DaftarAnggota& d);
bool tambahAnggota(DaftarAnggota& d, const Anggota& a);
bool ubahAnggota(DaftarAnggota& d, const string& id,
                 const string& namaBaru, const string& prodiBaru);
Anggota* cariAnggota(DaftarAnggota& d, const string& id);
void tampilAnggota(const DaftarAnggota& d);

void inisialisasi(DaftarTransaksi& d, int kapasitasAwal);
void bebaskan(DaftarTransaksi& d);
bool tambahTransaksi(DaftarTransaksi& d, const Transaksi& x);
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b,
                DaftarAnggota& a, const string& idAg,
                const string& kodeBk, const Tanggal& tgl,
                string* pesan = nullptr);
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b,
                    DaftarAnggota& a, int nomor,
                    const Tanggal& tgl);

bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b,
                    DaftarAnggota& a, int nomor,
                    const Tanggal& tgl, int& hariTerlambat,
                    int& denda, string* pesan = nullptr);
bool bukuSedangDipinjam(const DaftarTransaksi& t, const string& kode);
int tampilTransaksiAktif(const DaftarTransaksi& t);
int totalDendaRekursif(const Transaksi arr[], int n);
int riwayatAnggota(const Transaksi arr[], int n,
                   const string& id, bool cetak = true);
void tampilRiwayat(const Transaksi arr[], int n, const string& id);

void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN], int tahun = 0);
int kategoriTerpopuler(const int rekap[][JML_BULAN]);
void tampilRekap(const int rekap[][JML_BULAN],
                 const string namaKategori[]);

bool simpanData(const DaftarBuku& b, const DaftarAnggota& a,
                const DaftarTransaksi& t, const string& awalan = "sipus_");
bool muatData(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t,
              const string& awalan = "sipus_");

#endif
