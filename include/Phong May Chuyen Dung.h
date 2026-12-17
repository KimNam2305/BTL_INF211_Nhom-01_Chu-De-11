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
void nhap() override {
  PhongMay::nhap();
cout<<"Nhap phan mem chuyen dung:"<<endl;
getline(cin,PhanMemChuyenDung);
}
void xuat() override {
  PhongMay::xuat();
cout<<"phan mem chuyen dung la:"<<PhanMemChuyenDung<<endl;
}
string getPhanMemChuyenDung() {
  return PhanMemChuyenDung;
}
};
