#ifndef GIANGVIEN_H
#define GIANGVIEN_H
# include<iostream>
# include<string>
using namespace std;
class GiangVien {
  private:
      string maGV;
      string HoTen;
      string ChuyenMon;
  public:
    GiangVien() {
       maGV="";
      HoTen="";
      ChuyenMon="";
  }
    GiangVien(string ma, string hoTen, string chuyenMon)
  {
      maGV=ma;
      HoTen=hoTen;
      ChuyenMon=chuyenMon;
  }
  void nhap() {
    cout<<"Nhap ma giang vien:"<<endl;
      getline(cin,maGV);
    cout<<"Nhap ho ten:"<<endl;
      getline(cin,HoTen);
    cout<<"Nhap chuyen mon:"<<endl;
      getline(cin,ChuyenMon);
}
  void xuat() {
    cout<<"Ma giang vien la:"<<maGV<<endl;
    cout<<"Ho ten la:"<<HoTen<<endl;
    cout<<"Chuyen mon la:"<<ChuyenMon<<endl;
}
      string getMaGV() {
        return maGV;
}
      string getHoTen() {
        return HoTen;
}
};
#endif
