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
if(Lop.getLoaiLop()==2 && Lop.getSiSo()<=SucChuaToiDa && Lop.getSiSo()<=SoMayTinh) {
return true;
}
return false;
}
int getSoMayTinh() {
return SoMayTinh;
}
};
#endif
