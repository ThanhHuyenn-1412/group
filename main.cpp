// Chu de 8 - Quan ly tour du lich (INF211 - Lap trinh huong doi tuong)
#include <iostream>

#include "NhapLieu.h"
#include "QuanLyTour.h"

using namespace std;
using namespace nhap;

static void hienMenu() {
    cout << "\n            QUAN LY TOUR DU LICH          \n"
         << " 1. Tao dich vu\n"
         << " 2. Tao goi tour\n"
         << " 3. Them thanh phan vao goi\n"
         << " 4. In cau truc goi dang cay\n"
         << " 5. Tinh gia theo so khach\n"
         << " 6. Lap hop dong\n"
         << " 7. Nap du lieu mau (Tour Da Nang 4N3D)\n"
         << " 0. Thoat\n"
         << "--------------------------------------------\n";
}


static GoiTour* chonGoi(QuanLyTour& ql, const string& loiMoi) {
    auto ds = ql.tatCaGoi();
    if (ds.empty()) throw LoiTour("Chua co goi tour nao. Hay tao goi tour truoc (muc 2).");
    cout << "Danh sach goi tour:\n";
    for (size_t i = 0; i < ds.size(); ++i) cout << "  " << i + 1 << ". " << ds[i]->moTa() << '\n';
    return ds[static_cast<size_t>(docSo(loiMoi, 1, static_cast<long long>(ds.size()))) - 1];
}

// 1. Tao dich vu
static void chucNangTaoDichVu(QuanLyTour& ql) {
    cout << "Loai dich vu:\n 1. Ve may bay\n 2. Ve xe\n 3. Khach san\n 4. Ve tham quan\n 0. Quay lai\n";
    long long c = docSo("Chon loai: ", 0, 4);
    if (c == 0) return;
    LoaiThanhPhan loai = static_cast<LoaiThanhPhan>(c);

    ThongSoDichVu ts;
    ts.ten = docChuoi("Ten dich vu: ");
    const long long GIA_MAX = 1000000000LL;
    switch (loai) {
        case LoaiThanhPhan::VeMayBay:
            ts.gia = docSo("Gia ve (VND/khach): ", 1, GIA_MAX);
            ts.soLieu = static_cast<int>(docSo("So gio bay: ", 1, 48));
            ts.ghiChu = docChuoi("Hang bay: ");
            break;
        case LoaiThanhPhan::VeXe:
            ts.gia = docSo("Gia ve xe (VND/khach): ", 1, GIA_MAX);
            ts.soLieu = static_cast<int>(docSo("So gio di chuyen: ", 1, 48));
            ts.ghiChu = docChuoi("Loai xe: ");
            break;
        case LoaiThanhPhan::KhachSan:
            ts.gia = docSo("Gia phong moi dem (VND/khach): ", 1, GIA_MAX);
            ts.soLieu = static_cast<int>(docSo("So dem: ", 1, 30));
            ts.soPhu = static_cast<int>(docSo("So sao (1-5): ", 1, 5));
            break;
        case LoaiThanhPhan::VeThamQuan:
            ts.gia = docSo("Gia ve (VND/khach): ", 1, GIA_MAX);
            ts.soLieu = static_cast<int>(docSo("So gio tham quan: ", 1, 24));
            ts.ghiChu = docChuoi("Dia diem: ");
            break;
    }
    const ThanhPhanTour& moi = ql.themGoc(ThanhPhanFactory::taoDichVu(loai, ts));
    cout << "Da tao: " << moi.moTa() << '\n';
}

// 2. Tao goi tour
static void chucNangTaoGoi(QuanLyTour& ql) {
    string ten = docChuoi("Ten goi tour: ");
    const ThanhPhanTour& moi = ql.themGoc(ThanhPhanFactory::taoGoi(ten));
    cout << "Da tao: " << moi.moTa() << '\n';
}

// 3. Them thanh phan vao goi
static void chucNangThemVaoGoi(QuanLyTour& ql) {
    if (ql.soGoc() == 0) throw LoiTour("Chua co thanh phan nao de them. Hay tao dich vu hoac goi tour truoc.");
    if (ql.tatCaGoi().empty()) throw LoiTour("Chua co goi tour nao. Hay tao goi tour truoc (muc 2).");
    ql.inDanhSachGoc();
    size_t i = static_cast<size_t>(docSo("Chon thanh phan can them (so): ", 1, static_cast<long long>(ql.soGoc()))) - 1;
    string tenThanhPhan = ql.goc(i).ten();
    GoiTour* dich = chonGoi(ql, "Chon goi dich (so): ");
    ql.themVaoGoi(i, *dich);
    cout << "Da them \"" << tenThanhPhan << "\" vao goi \"" << dich->ten() << "\".\n";
}

// 4. In cau truc dang cay
static void chucNangInCay(QuanLyTour& ql) {
    cout << "\n--- CAU TRUC CAY ---\n";
    ql.inTatCaCay();
}

// 5. Tinh gia theo so khach
static void chucNangTinhGia(QuanLyTour& ql) {
    GoiTour* goi = chonGoi(ql, "Chon goi can tinh gia (so): ");
    if (goi->soThanhPhan() == 0) throw LoiTour("Goi \"" + goi->ten() + "\" chua co thanh phan nao nen khong the tinh gia.");
    int n = static_cast<int>(docSo("So khach (1-1000): ", 1, 1000));
    auto kq = goi->baoGia(n);
    cout << "\n--- BAO GIA: " << goi->ten() << " ---\n";
    goi->inCay();
    cout << "Gia/khach (chua giam) : " << dinhDangTien(kq.giaMotKhach) << '\n'
         << "So khach              : " << kq.soKhach << '\n'
         << "Tong goc              : " << dinhDangTien(kq.tongGoc) << '\n'
         << "Giam gia nhom (" << kq.phanTramGiam << "%)  : -" << dinhDangTien(kq.tienGiam) << '\n'
         << "Phai tra              : " << dinhDangTien(kq.phaiTra) << '\n';
    if (kq.phanTramGiam == 0)
        cout << "(Giam " << GoiTour::PHAN_TRAM_GIAM << "% khi tu " << GoiTour::NGUONG_NHOM << " khach tro len)\n";
}

// 6. Lap hop dong
static void chucNangLapHopDong(QuanLyTour& ql) {
    GoiTour* goi = chonGoi(ql, "Chon goi tour cho hop dong (so): ");
    if (goi->soThanhPhan() == 0) throw LoiTour("Goi \"" + goi->ten() + "\" chua co thanh phan nao nen khong the lap hop dong.");
    string ten = docChuoi("Ho ten khach hang: ");
    string sdt = docSoDienThoai("So dien thoai: ");
    int n = static_cast<int>(docSo("So khach (1-1000): ", 1, 1000));
    ql.lapHopDong(KhachHang(ten, sdt), *goi, n);
    cout << "Tong doanh thu cac hop dong da lap: " << dinhDangTien(ql.tongDoanhThu()) << '\n';
}

// 7. Nap du lieu mau
static void chucNangNapMau(QuanLyTour& ql) {
    ql.napDuLieuMau();
    cout << "Da nap \"Tour Da Nang 4N3D\" gom ve may bay, khach san, Combo Ba Na, Combo Hoi An.\n";
}

int main() {
    khoiTaoConsole(); 
    QuanLyTour ql;
    try {
        for (;;) {
            hienMenu();
            long long chon = docSo("Chon chuc nang: ", 0, 7);
            if (chon == 0) break;
            try {
                switch (chon) {
                    case 1: chucNangTaoDichVu(ql); break;
                    case 2: chucNangTaoGoi(ql); break;
                    case 3: chucNangThemVaoGoi(ql); break;
                    case 4: chucNangInCay(ql); break;
                    case 5: chucNangTinhGia(ql); break;
                    case 6: chucNangLapHopDong(ql); break;
                    case 7: chucNangNapMau(ql); break;
                }
            } catch (const LoiTour& e) {  
                cout << "  [Loi] " << e.what() << '\n';
            }
        }
    } catch (const NgungNhap&) {
        cout << "\n(Ket thuc du lieu nhap)\n";
    }
    cout << "Tam biet!\n";
    return 0;
}
