class PhongThiNghiem:public PhongHoc {
protected:
int SoBoDungCu;
string LoaiThiNghiem;
public:
PhongThiNghiem() {
SoBoDungCu =0;
LoaiThiNghiem="";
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
  if(lop.getLoaiLop()==3 && lop.getSiSo()<=SucChuaToiDa && lop.getSiSo()<=SoBoDungCu) {
return true;
  }
return false;
}
int getSoBoDungCu() {
  return SoBoDungCu;
}
string getLoaiThiNghiem() {
  return LoaiThiNghiem;
}
};

