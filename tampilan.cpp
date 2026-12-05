#include "sipus.h"
#include <cctype>
#include <cstdlib>
#include <iostream>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <io.h>
#else
#include <unistd.h>
#endif

namespace {
bool aktif = false;
bool gWarna = false;
bool gUnicode = false;
#ifdef _WIN32
UINT gCpLama = 0;
#endif

const char* RST = "\033[0m";

struct Bingkai {
    const char *tl, *tr, *bl, *br, *h, *v, *lj, *rj;
};
const Bingkai UNI = {"\xE2\x95\xAD", "\xE2\x95\xAE", "\xE2\x95\xB0", "\xE2\x95\xAF",
                     "\xE2\x94\x80", "\xE2\x94\x82", "\xE2\x94\x9C", "\xE2\x94\xA4"};
const Bingkai ASC = {"+", "+", "+", "+", "-", "|", "+", "+"};
const Bingkai& bk() { return gUnicode ? UNI : ASC; }

const char* kodeWarna(char g) {
    switch (g) {
        case 'a': return "\033[38;5;81m";
        case 'g': return "\033[38;5;78m";
        case 'r': return "\033[38;5;203m";
        case 'y': return "\033[38;5;221m";
        case 'v': return "\033[38;5;141m";
        case 'd': return "\033[38;5;245m";
        case 'h': return "\033[1;38;5;81m";
        case 'k': return "\033[1;38;5;221m";
        case 'b': return "\033[1m";
        default: return "";
    }
}

string ulang(const char* s, int n) {
    string r;
    for (int i = 0; i < n; i++) r += s;
    return r;
}

int lebarTabel(const Kolom k[], int n) {
    int w = 2;
    for (int i = 0; i < n; i++) w += k[i].lebar;
    return w + 2 * (n - 1);
}

bool lokalUtf8() {
#ifdef _WIN32
    return true;
#else
    const char* nama[3] = {"LC_ALL", "LC_CTYPE", "LANG"};
    for (int i = 0; i < 3; i++) {
        const char* v = getenv(nama[i]);
        if (v != nullptr && v[0] != '\0')
            return keHurufKecil(v).find("utf") != string::npos;
    }
    return false;
#endif
}
}

void aktifkanWarna() {
    if (aktif) return;
    aktif = true;
#ifdef _WIN32
    bool tty = _isatty(_fileno(stdout)) != 0;
#else
    bool tty = isatty(1) != 0;
#endif
    bool layar = tty || getenv("SIPUS_WARNA") != nullptr;
    gWarna = layar && getenv("NO_COLOR") == nullptr;
    gUnicode = layar && getenv("SIPUS_ASCII") == nullptr && lokalUtf8();
#ifdef _WIN32
    if (tty) {
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        if (GetConsoleMode(h, &mode) && SetConsoleMode(h, mode | 0x0004)) {
            gCpLama = GetConsoleOutputCP();
            SetConsoleOutputCP(65001);
        } else {
            gWarna = gUnicode = false;
        }
    }
#endif
}

void matikanWarna() {
    if (!aktif) return;
    cout.flush();
#ifdef _WIN32
    if (gCpLama != 0) SetConsoleOutputCP(gCpLama);
#endif
    aktif = gWarna = gUnicode = false;
}

bool tampilanUnicode() { return gUnicode; }

string warnai(char gaya, const string& s) {
    if (!gWarna || s.empty()) return s;
    return string(kodeWarna(gaya)) + s + RST;
}

int lebarTampil(const string& s) {
    int w = 0;
    for (size_t i = 0; i < s.size(); i++) {
        unsigned char c = (unsigned char)s[i];
        if (c == 0x1B) {
            while (i < s.size() && s[i] != 'm') i++;
        } else if ((c & 0xC0) != 0x80) {
            w++;
        }
    }
    return w;
}

string padTampil(const string& s, int lebar, bool kanan) {
    int n = lebar - lebarTampil(s);
    if (n <= 0) return s;
    return kanan ? string(n, ' ') + s : s + string(n, ' ');
}

string potongTeks(const string& s, int lebar) {
    if (lebarTampil(s) <= lebar) return s;
    string elipsis = gUnicode ? "\xE2\x80\xA6" : "..";
    int target = lebar - (gUnicode ? 1 : 2);
    if (target < 0) target = 0;
    int cp = 0;
    size_t i = 0;
    while (i < s.size()) {
        if (((unsigned char)s[i] & 0xC0) != 0x80) {
            if (cp == target) break;
            cp++;
        }
        i++;
    }
    return s.substr(0, i) + elipsis;
}

string rupiah(long n) {
    string d = to_string(n < 0 ? -n : n), r;
    int c = 0;
    for (int i = (int)d.size() - 1; i >= 0; i--) {
        r.insert(r.begin(), d[i]);
        if (++c % 3 == 0 && i > 0) r.insert(r.begin(), '.');
    }
    return string(n < 0 ? "-" : "") + "Rp" + r;
}

string batang(long nilai, long maks, int lebar) {
    int n = maks > 0 ? (int)((nilai * lebar + maks - 1) / maks) : 0;
    if (nilai > 0 && n == 0) n = 1;
    return ulang(gUnicode ? "\xE2\x96\x88" : "#", n);
}

string itemMenu(int no, const string& label) {
    if (no == 0) return warnai('d', "[0] " + label);
    return warnai('k', "[" + to_string(no) + "]") + " " + label;
}

void pesan(Gaya g, const string& teks) {
    char w = 'a';
    string ikon = gUnicode ? "\xE2\x97\x8F" : "[i]";
    if (g == GAYA_SUKSES)          { w = 'g'; ikon = gUnicode ? "\xE2\x9C\x94" : "[+]"; }
    else if (g == GAYA_GALAT)      { w = 'r'; ikon = gUnicode ? "\xE2\x9C\x96" : "[x]"; }
    else if (g == GAYA_PERINGATAN) { w = 'y'; ikon = gUnicode ? "\xE2\x96\xB2" : "[!]"; }
    cout << "  " << warnai(w, ikon + " " + teks) << "\n";
}

void cetakPrompt(const string& label, const string& petunjuk) {
    string lab = label;
    if (!petunjuk.empty()) lab += " " + warnai('d', "(" + petunjuk + ")");
    cout << "  " << warnai('a', gUnicode ? "\xE2\x9D\xAF" : ">") << " "
         << padTampil(lab, 28) << warnai('d', ":") << " ";
    cout.flush();
}

void kotakAtas(int lebar, const string& judul) {
    const Bingkai& b = bk();
    cout << "  ";
    if (judul.empty()) {
        cout << warnai('d', string(b.tl) + ulang(b.h, lebar) + b.tr) << "\n";
        return;
    }
    string j = " " + judul + " ";
    int sisa = lebar - 1 - lebarTampil(j);
    if (sisa < 0) sisa = 0;
    cout << warnai('d', string(b.tl) + b.h) << warnai('h', j)
         << warnai('d', ulang(b.h, sisa) + b.tr) << "\n";
}

void kotakBaris(const string& isi, int lebar) {
    const Bingkai& b = bk();
    cout << "  " << warnai('d', b.v) << " " << padTampil(isi, lebar - 2) << " "
         << warnai('d', b.v) << "\n";
}

void kotakPemisah(int lebar) {
    const Bingkai& b = bk();
    cout << "  " << warnai('d', string(b.lj) + ulang(b.h, lebar) + b.rj) << "\n";
}

void kotakBawah(int lebar) {
    const Bingkai& b = bk();
    cout << "  " << warnai('d', string(b.bl) + ulang(b.h, lebar) + b.br) << "\n";
}

void tabelAtas(const Kolom k[], int n, const string& judul) {
    int lebar = lebarTabel(k, n);
    kotakAtas(lebar, judul);
    string baris;
    for (int i = 0; i < n; i++) {
        if (i > 0) baris += "  ";
        baris += warnai('h', padTampil(k[i].judul, k[i].lebar, k[i].kanan));
    }
    kotakBaris(baris, lebar);
    kotakPemisah(lebar);
}

void tabelBaris(const Kolom k[], int n, const string isi[], const char* gaya) {
    string baris;
    for (int i = 0; i < n; i++) {
        if (i > 0) baris += "  ";
        string s = padTampil(potongTeks(isi[i], k[i].lebar), k[i].lebar, k[i].kanan);
        char g = (gaya != nullptr) ? gaya[i] : '-';
        baris += (g == '-' || g == ' ') ? s : warnai(g, s);
    }
    kotakBaris(baris, lebarTabel(k, n));
}

void tabelPemisah(const Kolom k[], int n) { kotakPemisah(lebarTabel(k, n)); }

void tabelBawah(const Kolom k[], int n) { kotakBawah(lebarTabel(k, n)); }
