# include <iostream>
#ifndef TIETHOC_H
#define TIETHOC_H
using namespace std;
class TietHoc {
  private:
    int Ngay;
    int TietBatDau;
    int SoTiet;
  public:
  TietHoc() {
    Ngay=2;
    TietBatDau=1;
    SoTiet=1;
}
  TietHoc(int n,int bd,int st) {
    Ngay=n;
    TietBatDau=bd;
    SoTiet=st;
}
  void nhap() {
    cout<<"Nhap ngay hoc:"<<endl;
      cin>>Ngay;
    cout<<"Nhap tiet bat dau"<<endl;
      cin>>TietBatDau;
    cout<<"Nhap so tiet"<<endl;
      cin>>SoTiet;
}
  void xuat() {
    cout<<"Ngay hoc: "<<Ngay<<endl;
    cout<<"Tiet Bat Dau: "<<TietBatDau<<endl;
    cout<<"So Tiet la:"<<SoTiet<<endl;
}
  bool operator==(TietHoc t) const {
    if(Ngay!=t.Ngay) {
      return false;
}
  if(TietBatDau<t.TietBatDau+t.SoTiet && t.TietBatDau<TietBatDau+SoTiet) {
      return true;
}
      return false;
}
  bool operator<(TietHoc t) const {
    if(Ngay<t.Ngay) {
      return true;
}
  if(Ngay==t.Ngay && TietBatDau<t.TietBatDau) {
      return true;
}
      return false;
}
};
#endif
