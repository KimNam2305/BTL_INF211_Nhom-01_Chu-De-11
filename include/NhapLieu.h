//kiem tra co Tvien hoac Tep tieu de nhu vay chx 
#ifndef NHAPLIEU_H
//dinh nghia neu chx co
#define NHAPLIEU_H

#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

inline string docChuoi(const string& loiNhac)
{
  string s;
  while(true)
  {
    cout<<loiNhac;
    if (!getline(cin,s)) //het du lieu nhap
    { 
      cout<<"\nHet du lieu nhap.Thoat chuong trinh.\n";
      exit(0);
    }
    //bo khoang trang dau/cuoi
    size_t dau=s.find_first_not_of(" \t");
    size_t cuoi=s.find_last_not_of(" \t");
    if(dau==string::npos)
    {
      cout<<"Loi: khong dc de trong. Nhap lai.\n";
      continue;
    }
    return s.substr(dau,cuoi-dau+1);
  }
}
//Doc so nguyen ko lay cac ky tu chu cai
inline int docSo(const string& loiNhac) 
{
    while (true) 
    {
        string s = docChuoi(loiNhac);   // da loai rong
        try 
          {
            size_t viTri = 0;
            int so = stoi(s, &viTri);
            if (viTri != s.size()) 
            {    // vd "12abc"
                cout << "Loi: chi duoc nhap so nguyen. Nhap lai.\n";
                continue;
            }
            return so;
        } catch (...) 
          {                 // vd "abc" hoac so qua lon
            cout << "Loi: chi duoc nhap so nguyen. Nhap lai.\n";
        }
    }
}
//Doc so trong khonag [x,y]
inline int docSoTrongKhoang(const string& loiNhac, int tu, int den) 
{
    while (true) 
    {
        int so = docSo(loiNhac);
        if (so >= tu && so <= den) return so;
        cout << "Loi: phai nhap so tu " << tu << " den " << den << ". Nhap lai.\n";
    }
}

#endif

