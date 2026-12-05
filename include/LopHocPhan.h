#ifndef LOPHOCPHAN_H
#define LOPHOCPHAN_H

#include <iostream>
#include <string>
#include "TietHoc.h"
using namespace std;

class GiangVien;   // khai bao truoc, A se viet day du trong GiangVien.h

// Lop truu tuong: moi lop hoc phan deu co ma, ten, si so, tiet hoc, giang vien
class LopHocPhan {
protected:
    string maLop;
    string tenLop;
    int siSo;
    TietHoc tiet;
    GiangVien* giangVien;
public:
    LopHocPhan() : maLop(""), tenLop(""), siSo(0), giangVien(nullptr) {}
    LopHocPhan(string ma, string ten, int ss, TietHoc t, GiangVien* gv)
        : maLop(ma), tenLop(ten), siSo(ss), tiet(t), giangVien(gv) {}
    virtual ~LopHocPhan() {}

    string getMaLop() const { return maLop; }
    string getTenLop() const { return tenLop; }
    int getSiSo() const { return siSo; }
    TietHoc getTiet() const { return tiet; }
    GiangVien* getGiangVien() const { return giangVien; }

    // 1 = ly thuyet, 2 = thuc hanh (lop con ghi de)
    virtual int getLoaiLop() const = 0;
};

#endif
