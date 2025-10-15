#ifndef DEFINE_H
#define DEFINE_H

// Dinh nghia hang 
#define MAX_MA_MH 9
#define MAX_TEN_MH 50
#define MAX_DON_VI 10

#define FILE_MH "MH.BIN"
#define FILE_HD "HD.BIN"
#define FILE_CTDH "CTDH.BIN"


// Dinh nghia struct
typedef struct {
    char ma_mh[MAX_MA_MH];
    char ten_mh[MAX_TEN_MH];
    char don_vi[MAX_DON_VI];
    int don_gia;
    int so_luong;
} MatHang;

typedef struct {
    int id; // So hoa don
    char ngay_hd[11]; // dd/mm/yyyy
    float tong_tien;
    float chiet_khau;
    float tong_thanh_toan;
} HoaDon;

typedef struct {
    int id; // So hoa don
    char ma_mh[MAX_MA_MH];
    int so_luong;
    int don_gia;
    float thanh_tien;
} ChiTietDonHang;

#endif
