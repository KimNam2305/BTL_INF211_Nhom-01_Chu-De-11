# include<iostream>
# include "LopHocPhan.h"
# include "GiangVien.h"
# include "PhongHoc.h"
# include "TietHoc.h"
using namespace std;
struct LichHoc {
  LopHocPhan* Lop;
  GiangVien* GiangVien;
  PhongHoc* Phong;
  TietHoc Tiet; 
};
class QuanLyLich() {
  private:
    LichHoc dsLich[100];
    int n;
  public:
    QuanLyLich() {
      n=0;
    }
bool KiemTraXungDot() {
  bool TrungPhong=false;
  bool TrungGiangVien=false;
  bool VuotSucChua=false;
for(int i=0;i<n;i++) {
  if(dsLich[i].Lop->getSiSo()>dsLich[i].Phong->getSucChua()) {
    cout<<"Lich"<<i+1<<"Vuot suc chua phong !"<<endl;
      VuotSucChua=true;
  }
}
for(int i=0;i<n-1;i++) {
  for(int j=i+1;j<n;j++) {
    if(dsLich[i].Tiet==dsLich[j].Tiet) {
      if(dsLich[i].Phong->getMaPhong()==dsLich[j].Phong->getMaPhong()) {
        cout<<"Lich"<<i+1<<"va Lich"<<j+1<<"bi trung phong hoc!"<<endl;
          TrungPhong=true;
    }
if(dsLich[i].GiangVien->getMaGV()==dsLich[j].GiangVien->getMaGV()) {
  cout<<"Lich"<<i+1<<"va Lich"<<j+1<<"bi trung giang vien!"<<endl;
          TrungGiangVien=true;
}
  }
}
}
if(TrungPhong==true||TrungGiangVien=true||VuotSucChua=true) {
  return true;
}
  return false;
}
void themLich(LopHocPhan& Lop,GiangVien& gv,PhongHoc& phong,TietHoc tiet) {
  if(n>=100) {
    cout<<"Danh sach da day!"<<endl;
      return;
  }
if(Lop.getSiSo()> phong.getSucChua()) {
  cout<<"Loi:Si so vuot suc chua phong!"<<endl;
    return;
}
for(int i=0;i<n;i++) {
  if(dsLich[i].giangvien->getMaGV()==gv.getMaGV()) {
    cout<<"Loi:Trung giang vien!"<<endl;
      return;
  }
}
dsLich[n].Lop=&Lop;
dsLich[n].GiangVien=&gv;
dsLich[n].Phong=&phong;
dsLich[n].Tiet=&tiet;
n++;
cout<<"Them lich hoc thanh cong!"<<endl;
}
void xuatDanhSachLich() {
  for(int i=0;i<n;i++) {
    cout<<"LichHoc"<<i+1<<endl;
      dsLich[i].Lop->xuat();
      dsLich[i].GiangVien->xuat();
      dsLich[i].Phong->xuat();
      dsLich[i].Tiet->xuat();
  }
}
};
void xemLichTheoPhong() {
  string maPhong;
  bool timThay=false;
  cout<<"Nhap ma phong can xem:";
  cin>>maPhong;
for(int i=0;i<n;i++) {
  if(dsLich[i].Phong->getMaPhong()==maPhong) {
    cout<<"LichHoc"<<i+1<<endl;
    dsLich[i].Lop->xuat();
    dsLich[i].GiangVien->xuat();
    dsLich[i].Phong->xuat();
    dsLich[i].Tiet.xuat();
    timThay=true;
  }
}
if(timThay==false) {
  cout<<"Khong tim thay lich hoc cua phong nay!"<<endl;
  }
}
void xemLichTheoGiangVien() {
  string maGV;
  bool timThay=false;
  cout<<"Nhap ma giang vien can xem:";
  cin>> maGV;
for(int i=0;i<n;i++) {
  if(dsLich[i].GiangVien->getMaGV()==maGV) {
    cout<<"LichHoc"<<i+1<<endl;
    dsLich[i].Lop->xuat();
    dsLich[i].GiangVien->xuat();
    dsLich[i].Phong->xuat();
    dsLich[i].Tiet.xuat();
    timThay=true;
  }
}
if(timThay==false) {
  cout<<"Khong tim thay lich hoc cua giang vien nay!"<<endl;
  }
}






