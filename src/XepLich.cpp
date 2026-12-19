#include "XepLich.h"
#include "QuanLyLich.h"
// Chien luoc 1: thu tung phong, chon phong hop le co suc chua NHO NHAT
string XepTheoPhongPhuHop::xep(QuanLyLich& ql, LopHocPhan& lop)
{
    const vector<PhongHoc*>& dsPhong = ql.getDsPhong();
    const vector<LopHocPhan*>& dsLop = ql.getDsLop();
    PhongHoc* tot = nullptr;
    string loiDauTien;
    for (size_t i = 0; i < dsPhong.size(); i++)
    {
        string loi = lop.kiemTraXep(*dsPhong[i], dsLop);
        if (loi.empty())
        {
            if (tot == nullptr || dsPhong[i]->getSucChuaToiDa() < tot->getSucChuaToiDa())
            {
                tot = dsPhong[i];
            }
        }
        else if (loiDauTien.empty())
        {
            loiDauTien = loi;
        }
    }
    if (tot == nullptr)
    {
        return loiDauTien.empty() ? "Loi: chua co phong nao trong he thong." : loiDauTien;
    }
    lop.setPhong(tot);
    return "";
}
// Chien luoc 2: neu giang vien ban thi bao ngay, nguoc lai xep vao phong hop le dau tien
string XepTheoLichGiangVien::xep(QuanLyLich& ql, LopHocPhan& lop)
{
    const vector<PhongHoc*>& dsPhong = ql.getDsPhong();
    const vector<LopHocPhan*>& dsLop = ql.getDsLop();
    string loiDauTien;
    for (size_t i = 0; i < dsPhong.size(); i++)
    {
        string loi = lop.kiemTraXep(*dsPhong[i], dsLop);
        if (loi.empty())
        {
            lop.setPhong(dsPhong[i]);
            return "";
        }
        if (loi.find("giang vien") != string::npos)
        {
            return loi;   // GV ban: khong can thu phong khac
        }
        if (loiDauTien.empty())
        {
            loiDauTien = loi;
        }
    }
    return loiDauTien.empty() ? "Loi: chua co phong nao trong he thong." : loiDauTien;
}
