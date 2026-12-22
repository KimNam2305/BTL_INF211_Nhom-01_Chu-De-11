#ifndef LOPHOCPHAN_H
#define LOPHOCPHAN_H

#include <iostream>
#include <string>
#include <vector>
#include "TietHoc.h"
using namespace std;

class GiangVien;   // khai bao truoc, A se viet day du trong GiangVien.h
class PhongHoc;    // khai bao truoc
// Lop truu tuong: moi lop hoc phan deu co ma, ten, si so, tiet hoc, giang vien
class LopHocPhan {
protected:
     string maLop;
     string tenLop;
     int siSo;
     TietHoc tiet;
     GiangVien* giangVien;
     PhongHoc* phong;   // phong da duoc xep, nullptr neu chua xep

    // Cac buoc cua Template Method (tra ve "" neu hop le, nguoc lai la thong bao loi)
     string kiemTraSucChua(PhongHoc& p) const;
     virtual string kiemTraLoaiPhong(PhongHoc& p) const = 0;   // lop con ghi de
     string kiemTraTrungPhong(PhongHoc& p, const vector<LopHocPhan*>& dsLop) const;
     string kiemTraTrungGiangVien(const vector<LopHocPhan*>& dsLop) const;
public:
     LopHocPhan() : maLop(""), tenLop(""), siSo(0), giangVien(nullptr), phong(nullptr) {}
     LopHocPhan(string ma, string ten, int ss, TietHoc t, GiangVien* gv)
        : maLop(ma), tenLop(ten), siSo(ss), tiet(t), giangVien(gv), phong(nullptr) {}
     virtual ~LopHocPhan() {}

     string getMaLop() const { return maLop; }
     string getTenLop() const { return tenLop; }
     int getSiSo() const { return siSo; }
     TietHoc getTiet() const { return tiet; }
     GiangVien* getGiangVien() const { return giangVien; }
     PhongHoc* getPhong() const { return phong; }
     void setPhong(PhongHoc* p) { phong = p; }

    // 1 = ly thuyet, 2 = thuc hanh (lop con ghi de)
     virtual int getLoaiLop() const = 0;
     virtual bool canChuyenDung() const { return false; }
    // Template Method: tra ve "" neu xep duoc, nguoc lai tra ve loi dau tien gap
     string kiemTraXep(PhongHoc& p, const vector<LopHocPhan*>& dsLop) const;
};

#endif
