#ifndef PHONGMAY_H
#define PHONGMAY_H
# include<iostream>
# include<string>
# include"PhongHoc.h"
# include"LopHocPhan.h"
using namespace std;
class PhongMay:public PhongHoc {
protected:
  int SoMayTinh;
public:
PhongMay() {
  SoMayTinh=0;
  }
PhongMay(string tang, string ten, int sucChua, int soMay) : PhongHoc(tang, ten, sucChua)
  {
    SoMayTinh=soMay;
  }
void nhap() override {
  PhongHoc::nhap();
  cout<<"Nhap so may tinh"<<endl;
  cin>>SoMayTinh;
  cin.ignore();
}
void xuat() override {
  PhongHoc::xuat();
  cout<<"So may tinh cua phong la:"<<SoMayTinh<<endl;
}
bool phuHopVoi(const LopHocPhan& Lop) override {
  if(Lop.getLoaiLop()==2 && !Lop.canChuyenDung() && Lop.getSiSo()<=SucChuaToiDa && Lop.getSiSo()<=SoMayTinh) {
    return true;
  }
  return false;
}
int sucChua() const override
{
  return SucChuaToiDa;
}
int getSoMayTinh() {
  return SoMayTinh;
}
};
#endif
