#ifndef MAT_HANG_H
#define MAT_HANG_H
#include "define.h"

/*
void themMatHang();
void suaMatHang();
void xoaMatHang();
void hienThiMatHang();
void timKiemMatHang();
void nhapThemHang(const char *ma_mh); 
*/


int themMatHang(MatHang *outMH);
int suaMatHang(MatHang *outMH);
int xoaMatHang(MatHang *outMH);
int hienThiMatHang();
int timKiemMatHang(MatHang *outMH);
void nhapThemHang(const char *ma_mh); 
#endif
