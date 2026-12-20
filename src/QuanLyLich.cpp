#include "QuanLyLich.h"

QuanLyLich::QuanLyLich() : chienLuoc(new XepTheoPhongPhuHop())
{
}

QuanLyLich::~QuanLyLich()
{
    for (size_t i = 0; i < dsPhong.size(); i++)
    {
        delete dsPhong[i];
    }
    for (size_t i = 0; i < dsLop.size(); i++)
    {
        delete dsLop[i];
    }
    for (size_t i = 0; i < dsGV.size(); i++)
    {
        delete dsGV[i];
    }
    delete chienLuoc;
}

GiangVien* QuanLyLich::timGiangVien(const string& ma) const
{
    for (size_t i = 0; i < dsGV.size(); i++)
    {
        if (dsGV[i]->getMaGV() == ma)
        {
            return dsGV[i];
        }
    }
    return nullptr;
}

PhongHoc* QuanLyLich::timPhong(const string& ten) const
{
    for (size_t i = 0; i < dsPhong.size(); i++)
    {
        if (dsPhong[i]->getTenPhong() == ten)
        {
            return dsPhong[i];
        }
    }
    return nullptr;
}

LopHocPhan* QuanLyLich::timLop(const string& ma) const
{
    for (size_t i = 0; i < dsLop.size(); i++)
    {
        if (dsLop[i]->getMaLop() == ma)
        {
            return dsLop[i];
        }
    }
    return nullptr;
}

string QuanLyLich::xepLop(LopHocPhan& lop)
{
    if (lop.getPhong() != nullptr)
    {
        return "Loi: lop " + lop.getMaLop() + " da duoc xep phong roi.";
    }
    return chienLuoc->xep(*this, lop);
}

string QuanLyLich::xepLopVaoPhong(LopHocPhan& lop, PhongHoc& p)
{
    if (lop.getPhong() != nullptr)
    {
        return "Loi: lop " + lop.getMaLop() + " da duoc xep phong roi.";
    }
    string loi = lop.kiemTraXep(p, dsLop);
    if (loi.empty())
    {
        lop.setPhong(&p);
    }
    return loi;
}

int QuanLyLich::kiemTraXungDot() const
{
    int dem = 0;
    for (size_t i = 0; i < dsLop.size(); i++)
    {
        LopHocPhan* a = dsLop[i];
        if (a->getPhong() == nullptr)
        {
            continue;
        }
        if (a->getSiSo() > a->getPhong()->getSucChuaToiDa())
        {
            cout << "Xung dot suc chua: lop " << a->getMaLop() << " (" << a->getSiSo()
                 << ") vuot suc chua phong " << a->getPhong()->getTenPhong() << ".\n";
            dem++;
        }
        for (size_t j = i + 1; j < dsLop.size(); j++)
        {
            LopHocPhan* b = dsLop[j];
            if (b->getPhong() == nullptr)
            {
                continue;
            }
            TietHoc ta = a->getTiet();
            if (!(ta == b->getTiet()))
            {
                continue;
            }
            if (a->getPhong() == b->getPhong())
            {
                cout << "Xung dot phong: lop " << a->getMaLop() << " va " << b->getMaLop()
                     << " cung phong " << a->getPhong()->getTenPhong() << " cung tiet.\n";
                dem++;
            }
            if (a->getGiangVien() != nullptr && a->getGiangVien() == b->getGiangVien())
            {
                cout << "Xung dot giang vien: lop " << a->getMaLop() << " va " << b->getMaLop()
                     << " cung giang vien " << a->getGiangVien()->getMaGV() << " cung tiet.\n";
                dem++;
            }
        }
    }
    if (dem == 0)
    {
        cout << "Khong co xung dot nao.\n";
    }
    return dem;
}

void QuanLyLich::doiChienLuoc(int loai)
{
    delete chienLuoc;
    if (loai == 2)
    {
        chienLuoc = new XepTheoLichGiangVien();
    }
    else
    {
        chienLuoc = new XepTheoPhongPhuHop();
    }
}

string QuanLyLich::tenChienLuoc() const
{
    return chienLuoc->ten();
}

void QuanLyLich::xemTheoPhong(const string& tenPhong) const
{
    bool co = false;
    for (size_t i = 0; i < dsLop.size(); i++)
    {
        LopHocPhan* l = dsLop[i];
        if (l->getPhong() == nullptr || l->getPhong()->getTenPhong() != tenPhong)
        {
            continue;
        }
        cout << "- Lop " << l->getMaLop() << " (" << l->getTenLop() << "), si so " << l->getSiSo() << "\n";
        TietHoc t = l->getTiet();
        t.xuat();
        co = true;
    }
    if (!co)
    {
        cout << "Phong " << tenPhong << " chua co lop nao.\n";
    }
}

void QuanLyLich::xemTheoGiangVien(const string& maGV) const
{
    bool co = false;
    for (size_t i = 0; i < dsLop.size(); i++)
    {
        LopHocPhan* l = dsLop[i];
        if (l->getPhong() == nullptr || l->getGiangVien() == nullptr)
        {
            continue;
        }
        if (l->getGiangVien()->getMaGV() != maGV)
        {
            continue;
        }
        cout << "- Lop " << l->getMaLop() << " (" << l->getTenLop() << "), phong "
             << l->getPhong()->getTenPhong() << "\n";
        TietHoc t = l->getTiet();
        t.xuat();
        co = true;
    }
    if (!co)
    {
        cout << "Giang vien " << maGV << " chua co lop nao.\n";
    }
}
