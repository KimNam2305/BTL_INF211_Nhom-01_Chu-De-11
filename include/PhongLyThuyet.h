#ifndef PHONGLYTHUYET_H
#define PHONGLYTHUYET_H
# include <iostream>
# include <string>
# include "PhongHoc.h"
# include "LopHocPhan.h"
using namespace std;
class PhongLyThuyet:public PhongHoc {
protected:
int SoMayChieu;
int SoBangViet;
public:
PhongLyThuyet() {
SoMayChieu=0;
SoBangViet=0;
}
PhongLyThuyet(string tang, string ten, int sucChua, int mayChieu, int bangViet) : PhongHoc(tang, ten, sucChua)
{
SoMayChieu=mayChieu;
SoBangViet=bangViet;
}
void nhap() override {
  PhongHoc::nhap();
cout<<"Nhap so may chieu"<<endl;
cin>>SoMayChieu;
cout<<"Nhap so bang viet"<<endl;
cin>>SoBangViet;
cin.ignore();
}
void xuat() override {
  PhongHoc::xuat();
cout<<"So may chieu la:"<<SoMayChieu<<endl;
cout<<"So bang viet la:"<<SoBangViet<<endl;
}
bool phuHopVoi(const LopHocPhan& Lop) override {
  if(Lop.getLoaiLop()==1&& Lop.getSiSo()<=SucChuaToiDa) {
return true;
  }
return false;
}
int sucChua() const override
{
  return SucChuaToiDa;
}
int getSoMayChieu() {
  return SoMayChieu;
}
int getSoBangViet() {
  return SoBangViet;
}
};
#endif

