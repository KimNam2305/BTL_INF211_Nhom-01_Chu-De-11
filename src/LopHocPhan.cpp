#include "LopHocPhan.h"
#include "LopLyThuyet.h"
#include "LopThucHanh.h"
#include "PhongHoc.h"

// ---- Template Method: khung kiem tra, cac buoc chay lan luot ----
string LopHocPhan::kiemTraXep(PhongHoc& p, const vector<LopHocPhan*>& dsLop) const {
    string loi;
    loi = kiemTraSucChua(p);
    if (!loi.empty()) return loi;
    loi = kiemTraLoaiPhong(p);               // buoc ao: LopLyThuyet / LopThucHanh ghi de
    if (!loi.empty()) return loi;
    loi = kiemTraTrungPhong(p, dsLop);
    if (!loi.empty()) return loi;
    return kiemTraTrungGiangVien(dsLop);
}

string LopHocPhan::kiemTraSucChua(PhongHoc& p) const {
    if (siSo > p.getSucChuaToiDa())
        return "Loi: lop " + maLop + " vuot suc chua phong " + p.getTenPhong()
             + " (" + to_string(siSo) + " > " + to_string(p.getSucChuaToiDa()) + ").";
    return "";
}

string LopHocPhan::kiemTraTrungPhong(PhongHoc& p, const vector<LopHocPhan*>& dsLop) const {
    TietHoc t = tiet;
    for (size_t i = 0; i < dsLop.size(); i++) {
        const LopHocPhan* o = dsLop[i];
        if (o == this || o->getPhong() != &p) continue;
        if (t == o->getTiet())
            return "Loi: xung dot phong, phong " + p.getTenPhong() + " da co lop "
                 + o->getMaLop() + " cung tiet.";
    }
    return "";
}

string LopHocPhan::kiemTraTrungGiangVien(const vector<LopHocPhan*>& dsLop) const {
    if (giangVien == nullptr) return "";
    TietHoc t = tiet;
    for (size_t i = 0; i < dsLop.size(); i++) {
        const LopHocPhan* o = dsLop[i];
        if (o == this || o->getPhong() == nullptr) continue;   // chi xet lop da xep
        if (o->getGiangVien() == giangVien && t == o->getTiet())
            return "Loi: xung dot giang vien, giang vien dang day lop "
                 + o->getMaLop() + " cung tiet.";
    }
    return "";
}

// ---- Buoc kiem tra loai phong cua tung loai lop ----
string LopLyThuyet::kiemTraLoaiPhong(PhongHoc& p) const {
    if (!p.phuHopVoi(*this))
        return "Loi: lop ly thuyet " + maLop + " phai xep vao phong ly thuyet.";
    return "";
}

string LopThucHanh::kiemTraLoaiPhong(PhongHoc& p) const {
    if (!p.phuHopVoi(*this))
        return "Loi: lop thuc hanh " + maLop + " phai xep vao phong may hoac phong thi nghiem (du may/thiet bi).";
    return "";
}
