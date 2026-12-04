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
    size_t dau=s.find_first_not_of("\t");
    size_t cuoi=s.find_last_not_of("\t");
    if(dau==string::npos)
    {
      cout<<"Loi: khong dc de trong. Nhap lai.\n";
      continue;
    }
    return s.substr(dau,cuoi-dau+1);
  }
}
#endif

