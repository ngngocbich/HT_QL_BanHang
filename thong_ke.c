#include "thong_ke.h"
#include "define.h"
#include "utils.h"

// Cac ham thong ke
int thongKeTheoNgay() {
    char ngay[11];
    writeLog("Thong ke doanh thu theo ngay - Bat dau", NULL);
    printf("\nTHONG KE DOANH THU THEO NGAY\n");
    printf("Nhap ngay (dd/mm/yyyy): ");
    fgets(ngay, sizeof(ngay), stdin);
    xoaXuongDong(ngay);

    while (!kiemTraNgayHopLe(ngay)) {
        printf("Ngay khong hop le. Vui long nhap lai (dd/mm/yyyy): ");
        writeLog("Loi nhap", "Ngay khong hop le: %s", ngay);
        fgets(ngay, sizeof(ngay), stdin);
        xoaXuongDong(ngay);
    }
	
	writeLog("Nhap ngay", "Ngay duoc nhap: %s", ngay);
	
    FILE *file = fopen(FILE_HD, "rb");
    if (file == NULL) {
        printf("Khong the mo file HD.BIN\n");
        writeLog("Loi mo file", "Khong the mo file: %s", FILE_HD);
        return -1;
    }

    HoaDon hd;
    float tongDoanhThu = 0;
    int soHoaDon = 0;

    printf("\nDANH SACH HOA DON NGAY %s\n", ngay);
    printf("%-10s %-12s %-12s %-12s %-12s\n", 
           "So HD", "Ngay HD", "Tong tien", "Chiet khau", "Thanh toan");
    printf("----------------------------------------------------\n");

    while (fread(&hd, sizeof(HoaDon), 1, file)) {
        if (strcmp(hd.ngay_hd, ngay) == 0) {
            printf("HD%06d %-12s %12.0f %12.2f %12.0f\n", 
                   hd.id, hd.ngay_hd, hd.tong_tien, hd.chiet_khau, hd.tong_thanh_toan);
            tongDoanhThu += hd.tong_thanh_toan;
            soHoaDon++;
            
            writeLog("Hoa don", 
                     "HD%06d | Ngay: %s | Tong tien: %.0f | CK: %.0f | Tong thanh toan: %.2f",
                     hd.id, hd.ngay_hd, hd.tong_tien, hd.chiet_khau, hd.tong_thanh_toan);
        }
    }

    fclose(file);

    printf("\nTONG HOP NGAY %s\n", ngay);
    printf("So hoa don: %d\n", soHoaDon);
    printf("Tong doanh thu: %.0f\n", tongDoanhThu);
    
    writeLog("Tong hop", "So hoa don: %d | Tong doanh thu: %.0f", soHoaDon, tongDoanhThu);
    writeLog("Thong ke doanh thu theo ngay - Ket thuc", "Ngay: %s", ngay);
    return 1;
}

int thongKeTheoThang() {
    char thang[8]; // mm/yyyy
    printf("\nTHONG KE DOANH THU THEO THANG\n");
    printf("Nhap thang (mm/yyyy): ");
    fgets(thang, sizeof(thang), stdin);
    xoaXuongDong(thang);
    
    writeLog("Thong ke doanh thu", "Nguoi dung nhap thang: %s", thang);

    int th, nam;
    if (sscanf(thang, "%d/%d", &th, &nam) != 2 || th < 1 || th > 12 || nam < 1) {
        printf("Thang khong hop le.\n");
        writeLog("Loi nhap lieu", "Thang khong hop le: %s", thang);
        return -1;
    }

    FILE *file = fopen(FILE_HD, "rb");
    if (file == NULL) {
        printf("Khong the mo file HD.BIN\n");
        writeLog("Loi mo file", "Khong the mo file: %s", FILE_HD);
        return -1;
    }
	
	writeLog("Mo file", "Mo file hoa don thanh cong: %s", FILE_HD);
	
    HoaDon hd;
    float tongDoanhThu = 0;
    int soHoaDon = 0;
    char ngayThang[8]; // mm/yyyy

    printf("\nDANH SACH HOA DON THANG %s\n", thang);
    printf("%-10s %-12s %-12s %-12s %-12s\n", 
           "So HD", "Ngay HD", "Tong tien", "Chiet khau", "Thanh toan");
    printf("----------------------------------------------------\n");

    while (fread(&hd, sizeof(HoaDon), 1, file)) {
        int hdTh, hdNam;
        sscanf(hd.ngay_hd + 3, "%d/%d", &hdTh, &hdNam);
        
        if (hdTh == th && hdNam == nam) {
            printf("HD%06d %-12s %12.0f %12.2f %12.0f\n", 
                   hd.id, hd.ngay_hd, hd.tong_tien, hd.chiet_khau, hd.tong_thanh_toan);
            tongDoanhThu += hd.tong_thanh_toan;
            soHoaDon++;
            
            writeLog("Hoa don hop le",
                     "HD%06d - Ngay: %s, Tong tien: %.0f, CK: %.2f, Tong Thanh Toan: %.0f",
                     hd.id, hd.ngay_hd, hd.tong_tien, hd.chiet_khau, hd.tong_thanh_toan);
        }
    }

    fclose(file);
    writeLog("Dong file", "Da dong file: %s", FILE_HD);

    printf("\nTONG HOP THANG %s\n", thang);
    printf("So hoa don: %d\n", soHoaDon);
    printf("Tong doanh thu: %.0f\n", tongDoanhThu);
    
    writeLog("Thong ke hoan tat", "Thang: %s - So HD: %d - Doanh thu: %.0f",
             thang, soHoaDon, tongDoanhThu);

    return 1;
}

int thongKeTheoNam() {
    int nam;
    printf("\nTHONG KE DOANH THU THEO NAM\n");
    printf("Nhap nam: ");
    scanf("%d", &nam);
    getchar(); 
    writeLog("Thong ke doanh thu", "Nguoi dung nhap nam: %d", nam);

    if (nam < 1000 || nam > 9999) {
        printf("Nam khong hop le.\n");
        writeLog("Loi nhap lieu", "Nam khong hop le: %d", nam);
        return -1;
    }

    FILE *file = fopen(FILE_HD, "rb");
    if (file == NULL) {
        printf("Khong the mo file HD.BIN\n");
        writeLog("Loi mo file", "Khong the mo file: %s", FILE_HD);
        return -1;
    }
	
	writeLog("Mo file", "Mo file hoa don thanh cong: %s", FILE_HD);
	
    HoaDon hd;
    float tongDoanhThu = 0;
    int soHoaDon = 0;

    printf("\nDANH SACH HOA DON NAM %d\n", nam);
    printf("%-10s %-12s %-12s %-12s %-12s\n", 
           "So HD", "Ngay HD", "Tong tien", "Chiet khau", "Thanh toan");
    printf("----------------------------------------------------\n");

    while (fread(&hd, sizeof(HoaDon), 1, file)) {
        int hdNam;
        sscanf(hd.ngay_hd + 6, "%d", &hdNam);
        
        if (hdNam == nam) {
            printf("HD%06d %-12s %12.0f %12.2f %12.0f\n", 
                   hd.id, hd.ngay_hd, hd.tong_tien, hd.chiet_khau, hd.tong_thanh_toan);
            tongDoanhThu += hd.tong_thanh_toan;
            soHoaDon++;
            
            writeLog("Hoa don hop le",
                     "HD%06d - Ngay: %s, Tong tien: %.0f, CK: %.2f, Tong Thanh Toan: %.0f",
                     hd.id, hd.ngay_hd, hd.tong_tien, hd.chiet_khau, hd.tong_thanh_toan);
        }
    }

    fclose(file);

    printf("\nTONG HOP NAM %d\n", nam);
    printf("So hoa don: %d\n", soHoaDon);
    printf("Tong doanh thu: %.0f\n", tongDoanhThu);
    
    writeLog("Thong ke hoan tat", "Nam: %d - So HD: %d - Doanh thu: %.0f",
             nam, soHoaDon, tongDoanhThu);

    return 1;
}
