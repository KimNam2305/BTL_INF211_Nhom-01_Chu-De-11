#include <iostream>
#include <string>
#include "NhapLieu.h"
#include "TietHoc.h"
#include "GiangVien.h"
#include "PhongHoc.h"
#include "PhongLyThuyet.h"
#include "PhongMay.h"
#include "PhongMayChuyenDung.h"
#include "PhongThiNghiem.h"
#include "LopHocPhan.h"
#include "LopLyThuyet.h"
#include "LopThucHanh.h"
#include "XepLich.h"
#include "QuanLyLich.h"
using namespace std;
const int TOI_DA_LY_THUYET = 300;
const int TOI_DA_THUC_HANH = 50;
// ---------- Ham tro giup: hien thi danh sach danh so va chon bang so ----------
string loaiPhong(PhongHoc* p)
{
    if (dynamic_cast<PhongMayChuyenDung*>(p) != nullptr)
    {
        return "phong may chuyen dung";
    }
    if (dynamic_cast<PhongMay*>(p) != nullptr)
    {
        return "phong may";
    }
    if (dynamic_cast<PhongThiNghiem*>(p) != nullptr)
    {
        return "phong thi nghiem";
    }
    return "phong ly thuyet";
}

void inDanhSachPhong(QuanLyLich& ql)
{
    const vector<PhongHoc*>& ds = ql.getDsPhong();
    for (size_t i = 0; i < ds.size(); i++)
    {
        cout << i + 1 << ". " << ds[i]->getTenPhong() << " (" << loaiPhong(ds[i])
             << ", tang " << ds[i]->getTang() << ", suc chua " << ds[i]->getSucChuaToiDa() << ")\n";
    }
}

void inDanhSachGiangVien(QuanLyLich& ql)
{
    const vector<GiangVien*>& ds = ql.getDsGV();
    for (size_t i = 0; i < ds.size(); i++)
    {
        cout << i + 1 << ". " << ds[i]->getMaGV() << " - " << ds[i]->getHoTen() << "\n";
    }
}

void inDanhSachLop(QuanLyLich& ql)
{
    const vector<LopHocPhan*>& ds = ql.getDsLop();
    for (size_t i = 0; i < ds.size(); i++)
    {
        cout << i + 1 << ". " << ds[i]->getMaLop() << " - " << ds[i]->getTenLop()
             << " (" << (ds[i]->getLoaiLop() == 1 ? "ly thuyet" : "thuc hanh")
             << ", si so " << ds[i]->getSiSo() << ", "
             << (ds[i]->getPhong() == nullptr ? "chua xep" : "phong " + ds[i]->getPhong()->getTenPhong())
             << ")\n";
    }
}

// Chon 1 lop trong danh sach, tra ve nullptr neu he thong chua co lop
LopHocPhan* chonLop(QuanLyLich& ql)
{
    if (ql.getDsLop().empty())
    {
        cout << "Loi: chua co lop nao. Hay them lop truoc.\n";
        return nullptr;
    }
    inDanhSachLop(ql);
    int so = docSoTrongKhoang("Chon lop (nhap so): ", 1, (int)ql.getDsLop().size());
    return ql.getDsLop()[so - 1];
}

// ---------- Cac chuc nang cua menu (moi chuc nang la mot ham rieng) ----------

void themPhong(QuanLyLich& ql)
{
    cout << "--- THEM PHONG ---\n";
    cout << "1. Phong ly thuyet\n2. Phong may\n3. Phong may chuyen dung\n4. Phong thi nghiem\n";
    int loai = docSoTrongKhoang("Chon loai phong: ", 1, 4);
    string ten = docChuoi("Nhap ten phong: ");
    if (ql.timPhong(ten) != nullptr)
    {
        cout << "Loi: phong " << ten << " da ton tai.\n";
        return;
    }
    string tang = docChuoi("Nhap tang: ");
    int toiDa = (loai == 1) ? TOI_DA_LY_THUYET : TOI_DA_THUC_HANH;
    int sucChua = docSoTrongKhoang("Nhap suc chua (1-" + to_string(toiDa) + "): ", 1, toiDa);
    PhongHoc* p = nullptr;
    if (loai == 1)
    {
        int mayChieu = 1;  
        int bangViet = 1;
        p = new PhongLyThuyet(tang, ten, sucChua, mayChieu, bangViet);
    }
    else if (loai == 2)
    {
        int soMay = 30;
        p = new PhongMay(tang, ten, sucChua, soMay);
    }
    else if (loai == 3)
    {
        int soMay = 30;
        string phanMem = docChuoi("Nhap phan mem chuyen dung: ");
        p = new PhongMayChuyenDung(tang, ten, sucChua, soMay, phanMem);
    }
    else
    {
        int soBo = 50;
        string loaiTN = docChuoi("Nhap loai thi nghiem: ");
        p = new PhongThiNghiem(tang, ten, sucChua, soBo, loaiTN);
    }
    ql.themPhong(p);
    cout << "Them phong thanh cong.\n";
}

void themGiangVien(QuanLyLich& ql)
{
    cout << "--- THEM GIANG VIEN ---\n";
    string ma = docChuoi("Nhap ma giang vien: ");
    if (ql.timGiangVien(ma) != nullptr)
    {
        cout << "Loi: ma giang vien " << ma << " da ton tai.\n";
        return;
    }
    string hoTen = docChuoi("Nhap ho ten: ");
    string chuyenMon = docChuoi("Nhap chuyen mon: ");
    ql.themGiangVien(new GiangVien(ma, hoTen, chuyenMon));
    cout << "Them giang vien thanh cong.\n";
}

void themLop(QuanLyLich& ql)
{
    cout << "--- THEM LOP HOC PHAN ---\n";
    if (ql.getDsGV().empty())
    {
        cout << "Loi: chua co giang vien nao. Hay them giang vien truoc.\n";
        return;
    }
    cout << "1. Lop ly thuyet\n2. Lop thuc hanh\n";
    int loai = docSoTrongKhoang("Chon loai lop: ", 1, 2);
    string ma = docChuoi("Nhap ma lop: ");
    if (ql.timLop(ma) != nullptr)
    {
        cout << "Loi: ma lop " << ma << " da ton tai.\n";
        return;
    }
    string ten = docChuoi("Nhap ten lop: ");
    int toiDa = (loai == 1) ? TOI_DA_LY_THUYET : TOI_DA_THUC_HANH;
    int siSo = docSoTrongKhoang("Nhap si so (1-" + to_string(toiDa) + "): ", 1, toiDa);
    int ngay = docSoTrongKhoang("Nhap thu hoc (2-7): ", 2, 7);
    int tietBD = docSoTrongKhoang("Nhap tiet bat dau (1-12): ", 1, 12);
    int soTiet = docSoTrongKhoang("Nhap so tiet (1-" + to_string(13 - tietBD) + "): ", 1, 13 - tietBD);
    inDanhSachGiangVien(ql);
    int gv = docSoTrongKhoang("Chon giang vien (nhap so): ", 1, (int)ql.getDsGV().size());
    TietHoc tiet(ngay, tietBD, soTiet);
    if (loai == 1)
    {
        ql.themLop(new LopLyThuyet(ma, ten, siSo, tiet, ql.getDsGV()[gv - 1]));
    }
    else
    {
        int cd = docSoTrongKhoang("Can phong may chuyen dung? (0 = khong, 1 = co): ", 0, 1);
        ql.themLop(new LopThucHanh(ma, ten, siSo, tiet, ql.getDsGV()[gv - 1], cd == 1));
    }
    cout << "Them lop thanh cong.\n";
}

void xepLopVaoPhong(QuanLyLich& ql)
{
    cout << "--- XEP LOP VAO PHONG (chon phong thu cong) ---\n";
    LopHocPhan* lop = chonLop(ql);
    if (lop == nullptr)
    {
        return;
    }
    if (ql.getDsPhong().empty())
    {
        cout << "Loi: chua co phong nao. Hay them phong truoc.\n";
        return;
    }
    inDanhSachPhong(ql);
    int so = docSoTrongKhoang("Chon phong (nhap so): ", 1, (int)ql.getDsPhong().size());
    string loi = ql.xepLopVaoPhong(*lop, *ql.getDsPhong()[so - 1]);
    if (loi.empty())
    {
        cout << "Xep lop " << lop->getMaLop() << " vao phong " << lop->getPhong()->getTenPhong() << " thanh cong.\n";
    }
    else
    {
        cout << loi << "\n";
    }
}

void xepLopTuDong(QuanLyLich& ql)
{
    cout << "--- XEP LOP TU DONG (chien luoc: " << ql.tenChienLuoc() << ") ---\n";
    LopHocPhan* lop = chonLop(ql);
    if (lop == nullptr)
    {
        return;
    }
    string loi = ql.xepLop(*lop);
    if (loi.empty())
    {
        cout << "Da xep lop " << lop->getMaLop() << " vao phong " << lop->getPhong()->getTenPhong() << ".\n";
    }
    else
    {
        cout << loi << "\n";
    }
}

void kiemTraXungDot(QuanLyLich& ql)
{
    cout << "--- KIEM TRA XUNG DOT ---\n";
    ql.kiemTraXungDot();
}

void xemTheoPhong(QuanLyLich& ql)
{
    cout << "--- THOI KHOA BIEU THEO PHONG ---\n";
    if (ql.getDsPhong().empty())
    {
        cout << "Loi: chua co phong nao.\n";
        return;
    }
    inDanhSachPhong(ql);
    int so = docSoTrongKhoang("Chon phong (nhap so): ", 1, (int)ql.getDsPhong().size());
    ql.xemTheoPhong(ql.getDsPhong()[so - 1]->getTenPhong());
}

void xemTheoGiangVien(QuanLyLich& ql)
{
    cout << "--- THOI KHOA BIEU THEO GIANG VIEN ---\n";
    if (ql.getDsGV().empty())
    {
        cout << "Loi: chua co giang vien nao.\n";
        return;
    }
    inDanhSachGiangVien(ql);
    int so = docSoTrongKhoang("Chon giang vien (nhap so): ", 1, (int)ql.getDsGV().size());
    ql.xemTheoGiangVien(ql.getDsGV()[so - 1]->getMaGV());
}

void doiChienLuoc(QuanLyLich& ql)
{
    cout << "--- DOI CHIEN LUOC XEP ---\n";
    cout << "Hien tai: " << ql.tenChienLuoc() << "\n";
    cout << "1. Uu tien phong phu hop nhat\n2. Uu tien lich giang vien\n";
    int loai = docSoTrongKhoang("Chon chien luoc: ", 1, 2);
    ql.doiChienLuoc(loai);
    cout << "Da doi sang: " << ql.tenChienLuoc() << "\n";
}

// Du lieu mau de demo va kiem thu (theo chuong trinh dao tao Tin hoc, giang vien Vien CNTT)
void napDuLieuMau(QuanLyLich& ql)
{
    cout << "--- NAP DU LIEU MAU ---\n";
    if (!ql.getDsPhong().empty() || !ql.getDsLop().empty() || !ql.getDsGV().empty())
    {
        cout << "Loi: chi nap duoc khi he thong con trong.\n";
        return;
    }
    // 6 phong hoc: 3 ly thuyet, 1 phong may, 1 phong may chuyen dung, 1 phong thi nghiem
    ql.themPhong(new PhongLyThuyet("1", "A101", 60, 1, 2));
    ql.themPhong(new PhongLyThuyet("1", "A102", 40, 1, 1));
    ql.themPhong(new PhongLyThuyet("2", "A201", 120, 2, 3));
    ql.themPhong(new PhongMay("2", "B201", 40, 40));
    ql.themPhong(new PhongMayChuyenDung("2", "B202", 30, 30, "Python, Matlab"));
    ql.themPhong(new PhongThiNghiem("3", "C301", 20, 20, "Dien tu - IoT"));
    // 14 giang vien (ten Vien CNTT theo nhom mon; GV11-GV14 la ten gia lap cho cac mon dai cuong)
    GiangVien* gv01 = new GiangVien("GV01", "Thay Vinh", "Lap trinh");
    GiangVien* gv02 = new GiangVien("GV02", "Co Loan", "Lap trinh");
    GiangVien* gv03 = new GiangVien("GV03", "Thay Thanh", "May tinh va web");
    GiangVien* gv04 = new GiangVien("GV04", "Thay Tu", "Mang may tinh");
    GiangVien* gv05 = new GiangVien("GV05", "Thay An", "He dieu hanh va IoT");
    GiangVien* gv06 = new GiangVien("GV06", "Co Huong", "Co so du lieu");
    GiangVien* gv07 = new GiangVien("GV07", "Co Quyen", "Co so du lieu");
    GiangVien* gv08 = new GiangVien("GV08", "Co Lan Anh", "Co so du lieu");
    GiangVien* gv09 = new GiangVien("GV09", "Co Thanh", "Su pham");
    GiangVien* gv10 = new GiangVien("GV10", "Thay Tuoc", "Toan");
    GiangVien* gv11 = new GiangVien("GV11", "Thay Hung", "Triet hoc");
    GiangVien* gv12 = new GiangVien("GV12", "Co Lien", "Ly luan chinh tri");
    GiangVien* gv13 = new GiangVien("GV13", "Co Mai", "Ngoai ngu");
    GiangVien* gv14 = new GiangVien("GV14", "Thay Dung", "Giao duc the chat");
    ql.themGiangVien(gv01); ql.themGiangVien(gv02); ql.themGiangVien(gv03);
    ql.themGiangVien(gv04); ql.themGiangVien(gv05); ql.themGiangVien(gv06);
    ql.themGiangVien(gv07); ql.themGiangVien(gv08); ql.themGiangVien(gv09);
    ql.themGiangVien(gv10); ql.themGiangVien(gv11); ql.themGiangVien(gv12);
    ql.themGiangVien(gv13); ql.themGiangVien(gv14);
    // 17 lop ly thuyet: TietHoc(thu, tiet bat dau, so tiet)
    ql.themLop(new LopLyThuyet("LT01", "Triet hoc Mac-Lenin", 100, TietHoc(2, 1, 3), gv11));
    ql.themLop(new LopLyThuyet("LT02", "Phap luat dai cuong", 55, TietHoc(2, 4, 2), gv12));
    ql.themLop(new LopLyThuyet("LT03", "Tap hop va Logic", 45, TietHoc(3, 1, 2), gv10));
    ql.themLop(new LopLyThuyet("LT04", "Xac suat va thong ke", 38, TietHoc(3, 2, 3), gv10));
    ql.themLop(new LopLyThuyet("LT05", "Kinh te chinh tri Mac-Lenin", 55, TietHoc(3, 3, 2), gv12));
    ql.themLop(new LopLyThuyet("LT06", "Dai so tuyen tinh", 40, TietHoc(4, 1, 2), gv10));
    ql.themLop(new LopLyThuyet("LT07", "Toan roi rac", 50, TietHoc(4, 3, 3), gv10));
    ql.themLop(new LopLyThuyet("LT08", "Ngoai ngu 1", 50, TietHoc(2, 2, 2), gv13));
    ql.themLop(new LopLyThuyet("LT09", "Co so du lieu", 45, TietHoc(5, 1, 3), gv06));
    ql.themLop(new LopLyThuyet("LT10", "He quan tri co so du lieu", 42, TietHoc(5, 4, 3), gv07));
    ql.themLop(new LopLyThuyet("LT11", "Mang may tinh", 40, TietHoc(3, 7, 3), gv04));
    ql.themLop(new LopLyThuyet("LT12", "Nguyen ly he dieu hanh", 40, TietHoc(4, 7, 2), gv05));
    ql.themLop(new LopLyThuyet("LT13", "Lap trinh huong doi tuong", 45, TietHoc(6, 1, 3), gv01));
    ql.themLop(new LopLyThuyet("LT14", "Cau truc du lieu va giai thuat", 45, TietHoc(6, 4, 3), gv02));
    ql.themLop(new LopLyThuyet("LT15", "Tam ly hoc 1", 50, TietHoc(5, 7, 2), gv09));
    ql.themLop(new LopLyThuyet("LT16", "Giao duc hoc 1", 50, TietHoc(6, 7, 2), gv09));
    ql.themLop(new LopLyThuyet("LT17", "Tri tue nhan tao", 55, TietHoc(2, 7, 3), gv01));
    // 8 lop thuc hanh (tham so cuoi: true neu can phong may chuyen dung)
    ql.themLop(new LopThucHanh("TH01", "Thuc hanh Lap trinh co so", 35, TietHoc(2, 1, 3), gv01, false));
    ql.themLop(new LopThucHanh("TH02", "Thuc hanh Lap trinh nang cao", 30, TietHoc(3, 1, 3), gv02, false));
    ql.themLop(new LopThucHanh("TH03", "Thuc hanh Lap trinh Python", 28, TietHoc(4, 1, 3), gv02, true));
    ql.themLop(new LopThucHanh("TH04", "Thuc hanh Lap trinh web", 36, TietHoc(5, 7, 3), gv03, false));
    ql.themLop(new LopThucHanh("TH05", "Thuc hanh Co so du lieu", 40, TietHoc(4, 4, 3), gv08, false));
    ql.themLop(new LopThucHanh("TH06", "Thuc hanh Mang may tinh", 34, TietHoc(6, 7, 3), gv04, false));
    ql.themLop(new LopThucHanh("TH07", "Thuc hanh IoT va ung dung", 18, TietHoc(2, 4, 3), gv05, false));
    ql.themLop(new LopThucHanh("TH08", "Thuc hanh Kien truc may tinh", 36, TietHoc(5, 4, 3), gv03, false));
    cout << "Da nap 6 phong, 14 giang vien, 25 lop.\n";
}
void hienMenu(QuanLyLich& ql)
{
    cout << "\n===== QUAN LY THOI KHOA BIEU =====\n";
    cout << "Chien luoc xep hien tai: " << ql.tenChienLuoc() << "\n";
    cout << "1. Them phong\n";
    cout << "2. Them giang vien\n";
    cout << "3. Them lop hoc phan\n";
    cout << "4. Xep lop vao phong (chon phong)\n";
    cout << "5. Xep lop tu dong (theo chien luoc)\n";
    cout << "6. Kiem tra xung dot\n";
    cout << "7. Xem thoi khoa bieu theo phong\n";
    cout << "8. Xem thoi khoa bieu theo giang vien\n";
    cout << "9. Doi chien luoc xep\n";
    cout << "10. Nap du lieu mau\n";
    cout << "0. Thoat\n";
}

int main()
{
    QuanLyLich ql;
    int chon;
    do
    {
        hienMenu(ql);
        chon = docSoTrongKhoang("Nhap lua chon: ", 0, 10);
        switch (chon)
        {
            case 1: themPhong(ql); break;
            case 2: themGiangVien(ql); break;
            case 3: themLop(ql); break;
            case 4: xepLopVaoPhong(ql); break;
            case 5: xepLopTuDong(ql); break;
            case 6: kiemTraXungDot(ql); break;
            case 7: xemTheoPhong(ql); break;
            case 8: xemTheoGiangVien(ql); break;
            case 9: doiChienLuoc(ql); break;
            case 10: napDuLieuMau(ql); break;
            default: break;
        }
    } while (chon != 0);
    cout << "Tam biet!\n";
    return 0;
}
