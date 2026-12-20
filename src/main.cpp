#include <iostream>
#include <string>
#include "NhapLieu.h"
#include "TietHoc.h"
#include "GiangVien.h"
#include "PhongHoc.h"
#include "PhongLyThuyet.h"
#include "PhongMay.h"
#include "Phong May Chuyen Dung.h"
#include "PhongThiNghiem.h"
#include "LopHocPhan.h"
#include "LopLyThuyet.h"
#include "LopThucHanh.h"
#include "XepLich.h"
#include "QuanLyLich.h"
using namespace std;

// Gioi han theo de: lop ly thuyet toi da 300 sinh vien, lop thuc hanh toi da 50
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
        int mayChieu = docSoTrongKhoang("Nhap so may chieu (0-20): ", 0, 20);
        int bangViet = docSoTrongKhoang("Nhap so bang viet (0-20): ", 0, 20);
        p = new PhongLyThuyet(tang, ten, sucChua, mayChieu, bangViet);
    }
    else if (loai == 2)
    {
        int soMay = docSoTrongKhoang("Nhap so may tinh (1-" + to_string(TOI_DA_THUC_HANH) + "): ", 1, TOI_DA_THUC_HANH)
        p = new PhongMay(tang, ten, sucChua, soMay);
    }
    else if (loai == 3)
    {
        int soMay = docSoTrongKhoang("Nhap so may tinh (1-" + to_string(TOI_DA_THUC_HANH) + "): ", 1, TOI_DA_THUC_HANH)
        string phanMem = docChuoi("Nhap phan mem chuyen dung: ");
        p = new PhongMayChuyenDung(tang, ten, sucChua, soMay, phanMem);
    }
    else
    {
        int soBo = docSoTrongKhoang("Nhap so bo dung cu (1-" + to_string(TOI_DA_THUC_HANH) + "): ", 1, TOI_DA_THUC_HANH)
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

// Du lieu mau de demo va kiem thu
void napDuLieuMau(QuanLyLich& ql)
{
    cout << "--- NAP DU LIEU MAU ---\n";
    if (!ql.getDsPhong().empty() || !ql.getDsLop().empty() || !ql.getDsGV().empty())
    {
        cout << "Loi: chi nap duoc khi he thong con trong.\n";
        return;
    }
    ql.themPhong(new PhongLyThuyet("1", "A101", 60, 1, 2));
    ql.themPhong(new PhongLyThuyet("1", "A102", 40, 1, 1));
    ql.themPhong(new PhongMay("2", "B201", 40, 40));
    ql.themPhong(new PhongMayChuyenDung("2", "B202", 30, 30, "Matlab"));
    ql.themPhong(new PhongThiNghiem("3", "C301", 20, 20, "Hoa hoc"));
    GiangVien* gv1 = new GiangVien("GV01", "Nguyen Van An", "CNTT");
    GiangVien* gv2 = new GiangVien("GV02", "Tran Thi Binh", "Toan");
    ql.themGiangVien(gv1);
    ql.themGiangVien(gv2);
    ql.themLop(new LopLyThuyet("LT01", "Cau truc du lieu", 45, TietHoc(2, 1, 3), gv1));
    ql.themLop(new LopLyThuyet("LT02", "Giai tich", 30, TietHoc(2, 2, 2), gv2));
    ql.themLop(new LopLyThuyet("LT03", "Dai so", 35, TietHoc(2, 1, 2), gv1));
    ql.themLop(new LopLyThuyet("LT04", "Vat ly dai cuong", 100, TietHoc(4, 1, 2), gv2));
    ql.themLop(new LopThucHanh("TH01", "Thuc hanh lap trinh", 35, TietHoc(3, 1, 3), gv1, false));
    ql.themLop(new LopThucHanh("TH02", "Thuc hanh hoa", 18, TietHoc(5, 1, 3), gv2, false));
    cout << "Da nap 5 phong, 2 giang vien, 6 lop.\n";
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
