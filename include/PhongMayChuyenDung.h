#ifndef PHONGMAYCHUYENDUNG_H
#define PHONGMAYCHUYENDUNG_H
# include<iostream>
# include<string>
# include"PhongMay.h"
using namespace std;
class PhongMayChuyenDung:public PhongMay {
protected:
  string PhanMemChuyenDung;
public:
  PhongMayChuyenDung() {
    PhanMemChuyenDung="";
  }
  PhongMayChuyenDung(string tang, string ten, int sucChua, int soMay, string phanMem) : PhongMay(tang, ten, sucChua, soMay)
  {
    PhanMemChuyenDung=phanMem;
  }
void nhap() override {
  PhongMay::nhap();
  cout<<"Nhap phan mem chuyen dung:"<<endl;
  getline(cin,PhanMemChuyenDung);
}
void xuat() override {
  PhongMay::xuat();
  cout<<"phan mem chuyen dung la:"<<PhanMemChuyenDung<<endl;
}
bool phuHopVoi(const LopHocPhan& Lop) override
{
  return Lop.getLoaiLop()==2 && Lop.getSiSo()<=SucChuaToiDa && Lop.getSiSo()<=SoMayTinh;
}
string getPhanMemChuyenDung() {
  return PhanMemChuyenDung;
}
};
#endif
