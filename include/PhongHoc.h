# include<iostream>
# include<string>
# include "LopHocPhan.h"
# include guard;
using namespace std;
class Phong Hoc {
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
int getSucChuaToiDa() {
return SucChuaToiDa;
}
virtual bool phuHopVoi(const LopHocPhan& lop)=0;
virtual ~PhongHoc () {
}
};


