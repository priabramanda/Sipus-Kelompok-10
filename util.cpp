#include "sipus.h"
#include <cctype>

string keHurufKecil(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.size(); i++)
        r[i] = (char)tolower((unsigned char)r[i]);
    return r;
}

string keHurufBesar(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.size(); i++)
        r[i] = (char)toupper((unsigned char)r[i]);
    return r;
}

bool teksValid(const string& s) {
    return !s.empty() && s.find('|') == string::npos;
}

static bool awalanDanTigaAngka(const string& s, const string& awalan) {
    if (s.size() != 6 || s.compare(0, 3, awalan) != 0) return false;
    for (size_t i = 3; i < 6; i++)
        if (!isdigit((unsigned char)s[i])) return false;
    return true;
}

bool formatKodeBuku(const string& k) { return awalanDanTigaAngka(k, "BK-"); }
bool formatIdAnggota(const string& id) { return awalanDanTigaAngka(id, "AG-"); }

static int hariDalamBulan(int bulan, int tahun) {
    static const int h[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    bool kabisat = (tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0;
    return (bulan == 2 && kabisat) ? 29 : h[bulan - 1];
}

bool tanggalValid(const Tanggal& t) {
    if (t.tahun < 1900 || t.tahun > 2100) return false;
    if (t.bulan < 1 || t.bulan > 12) return false;
    return t.hari >= 1 && t.hari <= hariDalamBulan(t.bulan, t.tahun);
}

static long hariDariTanggal(const Tanggal& t) {
    long y = t.tahun, m = t.bulan, d = t.hari;
    if (m <= 2) y -= 1;
    long era = (y >= 0 ? y : y - 399) / 400;
    long yoe = y - era * 400;
    long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    return (int)(hariDariTanggal(akhir) - hariDariTanggal(awal));
}

Tanggal tambahHari(const Tanggal& t, int hari) {
    long z = hariDariTanggal(t) + hari + 719468;
    long era = (z >= 0 ? z : z - 146096) / 146097;
    long doe = z - era * 146097;
    long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    long y = yoe + era * 400;
    long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    long mp = (5 * doy + 2) / 153;
    long d = doy - (153 * mp + 2) / 5 + 1;
    long m = mp < 10 ? mp + 3 : mp - 9;
    Tanggal r;
    r.hari = (int)d;
    r.bulan = (int)m;
    r.tahun = (int)(y + (m <= 2 ? 1 : 0));
    return r;
}

string tanggalKeString(const Tanggal& t) {
    string h = to_string(t.hari), b = to_string(t.bulan);
    if (h.size() < 2) h = "0" + h;
    if (b.size() < 2) b = "0" + b;
    return h + "/" + b + "/" + to_string(t.tahun);
}
