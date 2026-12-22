#ifndef PHONGTHINGHIEM_H
#define PHONGTHINGHIEM_H
# include<iostream>
# include<string>
# include"PhongHoc.h"
# include"LopHocPhan.h"
using namespace std;
class PhongThiNghiem:public PhongHoc {
protected:
int SoBoDungCu;
string LoaiThiNghiem;
public:
  PhongThiNghiem() {
    SoBoDungCu =0;
    LoaiThiNghiem="";
  }
  PhongThiNghiem(string tang, string ten, int sucChua, int soBo, string loai) : PhongHoc(tang, ten, sucChua)
  {
    SoBoDungCu=soBo;
    LoaiThiNghiem=loai;
  }
void nhap() override {
  PhongHoc::nhap();
  cout<<"Nhap so bo dung cu:"<<endl;
  cin>>SoBoDungCu;
  cin.ignore();
  cout<<"Nhap loai thi nghiem"<<endl;
  getline(cin,LoaiThiNghiem);
}
void xuat() override {
  PhongHoc::xuat();
  cout<<"So Bo Dung cu la:"<<SoBoDungCu<<endl;
  cout<<"Loai thi nghiem la:"<<LoaiThiNghiem<<endl;
}
bool phuHopVoi(const LopHocPhan& Lop) override {
  if(Lop.getLoaiLop()==2 && !Lop.canChuyenDung() && Lop.getSiSo()<=SucChuaToiDa && Lop.getSiSo()<=SoBoDungCu) {
    return true;
  }
return false;
}
int sucChua() const override
{
  return SucChuaToiDa;
}
int getSoBoDungCu() {
  return SoBoDungCu;
}
string getLoaiThiNghiem() {
  return LoaiThiNghiem;
}
};
#endif
