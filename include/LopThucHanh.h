#ifndef LOPTHUCHANH_H
#define LOPTHUCHANH_H

#include "LopLyThuyet.h"

// Lop thuc hanh: loai lop = 2, co the can phong may chuyen dung
class LopThucHanh : public LopLyThuyet {
private:
    bool chuyenDung;
protected:
    string kiemTraLoaiPhong(PhongHoc& p) const override;
public:
    LopThucHanh() : LopLyThuyet(), chuyenDung(false) {}
    LopThucHanh(string ma, string ten, int ss, TietHoc t, GiangVien* gv, bool cd)
        : LopLyThuyet(ma, ten, ss, t, gv), chuyenDung(cd) {}
    int getLoaiLop() const override { return 2; }
    bool canChuyenDung() const override { return chuyenDung; }
};

#endif
