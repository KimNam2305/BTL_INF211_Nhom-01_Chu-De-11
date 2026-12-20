#ifndef QUANLYLICH_H
#define QUANLYLICH_H
#include <iostream>
#include <string>
#include <vector>
#include "TietHoc.h"
#include "GiangVien.h"
#include "LopHocPhan.h"
#include "PhongHoc.h"
#include "XepLich.h"
using namespace std;
// Lop dieu phoi: luu du lieu, kiem tra xung dot, chon chien luoc xep lich
class QuanLyLich
{
private:
    vector<PhongHoc*> dsPhong;
    vector<LopHocPhan*> dsLop;
    vector<GiangVien*> dsGV;
    XepLich* chienLuoc;
public:
    QuanLyLich();
    ~QuanLyLich();
    QuanLyLich(const QuanLyLich&) = delete;
    QuanLyLich& operator=(const QuanLyLich&) = delete;
    // Them du lieu (QuanLyLich so huu doi tuong, tu giai phong)
    void themPhong(PhongHoc* p)
    {
        dsPhong.push_back(p);
    }
    void themLop(LopHocPhan* l)
    {
        dsLop.push_back(l);
    }
    void themGiangVien(GiangVien* g)
    {
        dsGV.push_back(g);
    }

    const vector<PhongHoc*>& getDsPhong() const
    {
        return dsPhong;
    }
    const vector<LopHocPhan*>& getDsLop() const
    {
        return dsLop;
    }
    const vector<GiangVien*>& getDsGV() const
    {
        return dsGV;
    }
    // Tim theo ma (tra ve nullptr neu khong co)
    GiangVien* timGiangVien(const string& ma) const;
    PhongHoc* timPhong(const string& ten) const;
    LopHocPhan* timLop(const string& ma) const;
    // Xep lop: "" = thanh cong, nguoc lai la thong bao loi
    string xepLop(LopHocPhan& lop);                      // dung chien luoc hien tai
    string xepLopVaoPhong(LopHocPhan& lop, PhongHoc& p); // chon phong thu cong
    // Kiem tra 3 loai xung dot tren cac lop da xep, in ra man hinh, tra ve so xung dot
    int kiemTraXungDot() const;
    void doiChienLuoc(int loai);   // 1 = phong phu hop nhat, 2 = lich giang vien
    string tenChienLuoc() const;
    void xemTheoPhong(const string& tenPhong) const;
    void xemTheoGiangVien(const string& maGV) const;
};

#endif
