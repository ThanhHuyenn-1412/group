#include "NhapLieu.h"

#include <iostream>
#include <streambuf>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

namespace nhap {

#ifdef _WIN32
namespace {

std::wstring utf8SangWide(const std::string& s) {
    if (s.empty()) return std::wstring();
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0);
    std::wstring w(static_cast<size_t>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), &w[0], n);
    return w;
}

std::string wideSangUtf8(const std::wstring& w) {
    if (w.empty()) return std::string();
    int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), nullptr, 0, nullptr, nullptr);
    std::string s(static_cast<size_t>(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), &s[0], n, nullptr, nullptr);
    return s;
}


class BoDemXuatConsole : public std::streambuf {
    HANDLE      h_;
    std::string cho_;  

    void ghi(const char* s, std::streamsize n) {
        cho_.append(s, static_cast<size_t>(n));
        size_t cat = cho_.size();
        for (size_t j = 1; j <= 3 && j <= cho_.size(); ++j) {  
            unsigned char b = static_cast<unsigned char>(cho_[cho_.size() - j]);
            if ((b & 0xC0) == 0x80) continue;
            size_t can = b >= 0xF0 ? 4 : (b >= 0xE0 ? 3 : (b >= 0xC0 ? 2 : 1));
            if (can > j) cat = cho_.size() - j;
            break;
        }
        std::wstring w = utf8SangWide(cho_.substr(0, cat));
        DWORD daGhi = 0;
        if (!w.empty()) WriteConsoleW(h_, w.c_str(), static_cast<DWORD>(w.size()), &daGhi, nullptr);
        cho_.erase(0, cat);
    }

protected:
    int_type overflow(int_type c) override {
        if (c != traits_type::eof()) {
            char ch = static_cast<char>(c);
            ghi(&ch, 1);
        }
        return traits_type::not_eof(c);
    }
    std::streamsize xsputn(const char* s, std::streamsize n) override {
        ghi(s, n);
        return n;
    }

public:
    explicit BoDemXuatConsole(HANDLE h) : h_(h) {}
};

BoDemXuatConsole* boDemXuat = nullptr;

}  
#endif


static bool docDongHeThong(string& s) {
#ifdef _WIN32
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode;
    if (GetConsoleMode(hIn, &mode)) {
        wstring w;
        wchar_t buf[256];
        DWORD n = 0;
        for (;;) {
            if (!ReadConsoleW(hIn, buf, 256, &n, nullptr) || n == 0) return false;
            w.append(buf, n);
            if (w.find(L'\x1A') != wstring::npos) return false;  
            if (w.back() == L'\n') break;
        }
        while (!w.empty() && (w.back() == L'\n' || w.back() == L'\r')) w.pop_back();
        s = wideSangUtf8(w);
        return true;
    }
#endif

    s.clear();
    bool coKyTu = false;
    char c;
    while (cin.get(c)) {
        coKyTu = true;
        if (c == '\n') break;
        s += c;
    }
    return coKyTu;
}

void khoiTaoConsole() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode;
    if (GetConsoleMode(hOut, &mode) && boDemXuat == nullptr) {
        boDemXuat = new BoDemXuatConsole(hOut);
        cout.rdbuf(boDemXuat);
    }
#endif
}

static bool laKhoangTrang(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }

static bool laChuSo(char c) { return c >= '0' && c <= '9'; }


static string catKhoang(const string& s) {
    size_t a = 0, b = s.size();
    while (a < b && laKhoangTrang(s[a])) ++a;
    while (b > a && laKhoangTrang(s[b - 1])) --b;
    string kq;
    for (size_t i = a; i < b; ++i) kq += s[i];
    return kq;
}


static bool chuyenSoNguyen(const string& s, long long& kq) {
    size_t i = 0;
    bool am = false;
    if (i < s.size() && (s[i] == '+' || s[i] == '-')) {
        am = (s[i] == '-');
        ++i;
    }
    if (i == s.size()) return false;
    const unsigned long long MAX_DUONG = 9223372036854775807ULL;
    const unsigned long long gioiHan = am ? MAX_DUONG + 1ULL : MAX_DUONG;
    unsigned long long v = 0;
    for (; i < s.size(); ++i) {
        if (!laChuSo(s[i])) return false;
        unsigned long long d = static_cast<unsigned long long>(s[i] - '0');
        if (v > (gioiHan - d) / 10) return false; 
        v = v * 10 + d;
    }
    kq = am ? -static_cast<long long>(v - 1) - 1 : static_cast<long long>(v);
    return true;
}


static string chuoiKhongDau(unsigned long long u) {
    if (u == 0) return "0";
    string r;
    while (u > 0) {
        r.insert(r.begin(), static_cast<char>('0' + u % 10));
        u /= 10;
    }
    return r;
}

string soSangChuoi(long long v) {
    if (v >= 0) return chuoiKhongDau(static_cast<unsigned long long>(v));
    return "-" + chuoiKhongDau(0ULL - static_cast<unsigned long long>(v));
}

static string docDongTho(const string& loiMoi) {
    cout << loiMoi;
    string s;
    if (!docDongHeThong(s)) throw NgungNhap{}; 
    return catKhoang(s);
}

string docChuoi(const string& loiMoi) {
    for (;;) {
        string s = docDongTho(loiMoi);
        if (!s.empty()) return s;
        cout << "  [Loi] Khong duoc de trong, vui long nhap lai.\n";
    }
}

long long docSo(const string& loiMoi, long long tu, long long den) {
    for (;;) {
        string s = docDongTho(loiMoi);
        if (s.empty()) {
            cout << "  [Loi] Khong duoc de trong, vui long nhap lai.\n";
            continue;
        }
        long long v = 0;
        if (!chuyenSoNguyen(s, v)) {
            cout << "  [Loi] \"" << s << "\" khong phai so nguyen hop le.\n";
            continue;
        }
        if (v < tu || v > den) {
            cout << "  [Loi] Gia tri phai nam trong khoang " << tu << " den " << den << ".\n";
            continue;
        }
        return v;
    }
}

string docSoDienThoai(const string& loiMoi) {
    for (;;) {
        string s = docChuoi(loiMoi);
        bool hopLe = s.size() >= 9 && s.size() <= 11;
        for (char c : s)
            if (!laChuSo(c)) hopLe = false;
        if (hopLe) return s;
        cout << "  [Loi] So dien thoai phai gom 9-11 chu so.\n";
    }
}

string dinhDangTien(long long v) {
    bool am = v < 0;
    unsigned long long u = am ? 0ULL - static_cast<unsigned long long>(v) : static_cast<unsigned long long>(v);
    string so = chuoiKhongDau(u);
    string kq;
    int dem = 0;
    for (int i = static_cast<int>(so.size()) - 1; i >= 0; --i) {
        kq.insert(kq.begin(), so[static_cast<size_t>(i)]);
        if (++dem % 3 == 0 && i > 0) kq.insert(kq.begin(), '.');
    }
    return (am ? "-" : "") + kq + " VND";
}

} 
