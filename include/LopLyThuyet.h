#ifndef LOPLYTHUYET_H
#define LOPLYTHUYET_H

#include "LopHocPhan.h"

// Lop ly thuyet: loai lop = 1
class LopLyThuyet : public LopHocPhan {
public:
    LopLyThuyet() : LopHocPhan() {
        protected:
        string kiemTraLoaiPhong(PhongHoc& p) const override;
    }
    LopLyThuyet(string ma, string ten, int ss, TietHoc t, GiangVien* gv)
        : LopHocPhan(ma, ten, ss, t, gv) {}

    int getLoaiLop() const override { return 1; }
};

#endif
