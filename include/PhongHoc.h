#ifndef PHONGHOC_H
#define PHONGHOC_H
# include<iostream>
# include<string>
# include "LopHocPhan.h"
using namespace std;
class PhongHoc {
protected:
  string Tang;
  string TenPhong;
  int SucChuaToiDa;
public:
  PhongHoc() {
    Tang="";
    TenPhong="";
    SucChuaToiDa=0;
  }
  PhongHoc(string tang, string ten, int sucChua)
  {
    Tang=tang;
    TenPhong=ten;
    SucChuaToiDa=sucChua;
  }
virtual void nhap() {
  cout<<"Nhap tang"<<endl;
  getline(cin,Tang);
    cout<<"Nhap ten phong"<<endl;
  getline(cin,TenPhong);
    cout<<"Nhap Suc Chua Toi Da"<<endl;
    cin>>SucChuaToiDa;
    cin.ignore();
}
virtual void xuat() {
  cout<<"Tang la: "<<Tang<<endl;
  cout<<"Ten phong la: "<<TenPhong<<endl;
  cout<<"Suc Chua Toi Da la: "<<SucChuaToiDa<<endl;
}
string getTang() {
  return Tang;
}
string getTenPhong() {
  return TenPhong;
}
virtual int sucChua() const
{
  return SucChuaToiDa;
}
int getSucChuaToiDa() {
  return sucChua();
}
virtual bool phuHopVoi(const LopHocPhan& lop)=0;
virtual ~PhongHoc () {
}
};
#endif

