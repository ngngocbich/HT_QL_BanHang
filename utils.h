#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>
#include <stdarg.h>
#include <conio.h>



void nhapChuoiCoGioiHan(const char *prompt, char *buffer, size_t max_len);
void nhapChuoiTuyChon(const char *prompt, char *buffer, size_t max_len);
void xoaXuongDong(char *s);
void loaiBoPhanTram(char *s);

int kiemTraDinhDangSoNguyen(const char *prompt, int min_value);
void nhapSoTuyChon(const char *prompt, int *dest, int min_value);
int kiemTraSoThuc(const char *s);
bool containsDigit(const char *str);

int kiemTraNgayHopLe(const char *ngay);
int kiemTraDinhDangMaMH(const char *ma_mh);


#endif

