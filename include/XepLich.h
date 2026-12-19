#ifndef XEPLICH_H
#define XEPLICH_H
#include <string>
using namespace std;
class QuanLyLich;
class LopHocPhan;
// Giao dien chien luoc xep lich (Strategy)
class XepLich
{
public:
    virtual ~XepLich()
    {
    }
    // Xep 1 lop vao phong thich hop. Tra ve "" neu thanh cong, nguoc lai tra ve thong bao loi.
    virtual string xep(QuanLyLich& ql, LopHocPhan& lop) = 0;
    virtual string ten() const = 0;
};
// Chien luoc 1: uu tien phong phu hop nhat (phong du cho nho nhat)
class XepTheoPhongPhuHop : public XepLich
{
public:
    string xep(QuanLyLich& ql, LopHocPhan& lop) override;
    string ten() const override
    {
        return "Uu tien phong phu hop nhat";
    }
};
// Chien luoc 2: uu tien lich giang vien (giang vien ban thi khong xep)
class XepTheoLichGiangVien : public XepLich
{
public:
    string xep(QuanLyLich& ql, LopHocPhan& lop) override;
    string ten() const override
    {
        return "Uu tien lich giang vien";
    }
};
#endif
