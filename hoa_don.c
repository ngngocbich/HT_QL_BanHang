#include "hoa_don.h"
#include "utils.h"
#include "define.h"

/* Cac ham quan ly hoa don */
int taoSoHoaDon(const char *ten_file) {
    FILE *fb = fopen(ten_file, "rb");
    if (!fb) return 1; // File chua ton tai => Ma hoa don dau tien la 1

    HoaDon hd;
    int maxID = 0;

    while (fread(&hd, sizeof(HoaDon), 1, fb)) {
        if (hd.id > maxID)
            maxID = hd.id;
    }

    fclose(fb);
    return maxID + 1;
}

int themHoaDon(HoaDon *outHD) {
    HoaDon hd;
    FILE *fb = fopen(FILE_HD, "ab+");
    if (fb == NULL) {
        printf("Khong the mo file HD.BIN\n");
        writeLog("Them hoa don - Loi", "Khong mo duoc file HD.BIN");
        return -1;
    }

    printf("\nTHEM HOA DON\n");
    writeLog("Them hoa don", "Bat dau them hoa don moi");

    hd.id = taoSoHoaDon(FILE_HD);
    printf("So hoa don: HD%06d\n", hd.id);
    writeLog("Them hoa don", "So hoa don duoc tao: HD%06d", hd.id);

    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    printf("Ngay hoa don (dd/mm/yyyy): ");
    fgets(hd.ngay_hd, sizeof(hd.ngay_hd), stdin);
    xoaXuongDong(hd.ngay_hd);

    while (!kiemTraNgayHopLe(hd.ngay_hd)) {
        printf("Ngay khong hop le. Vui long nhap lai (dd/mm/yyyy): ");
        fgets(hd.ngay_hd, sizeof(hd.ngay_hd), stdin);
        xoaXuongDong(hd.ngay_hd);
    } 
	
    writeLog("Them hoa don", "Ngay hoa don: %s", hd.ngay_hd);
    
    hd.tong_tien = 0;
    hd.chiet_khau = 0;
    hd.tong_thanh_toan = 0;

    if (fwrite(&hd, sizeof(HoaDon), 1, fb) != 1) {
        printf("Loi khi ghi hoa don vao file.\n");
        writeLog("Them hoa don - Loi", "Ghi hoa don vao file that bai.");
        fclose(fb);
        return 0;
    } else {
        printf("Da them hoa don thanh cong.\n");
        writeLog("Them hoa don", 
                 "Them thanh cong hoa don: HD%06d | Ngay: %s | Tong tien: %d | Chiet khau: %.2f | Tong thanh toan: %.0f", 
                 hd.id, hd.ngay_hd, hd.tong_tien, hd.chiet_khau, hd.tong_thanh_toan);
        *outHD = hd;
        fclose(fb);
        return 1;
    }
}

// Ham sua hoa don 
int suaHoaDon(HoaDon *outHD) {
    HoaDon hd;
    int found = 0;
    long pos = 0;
    char buffer[50];
    int n = 0;

    printf("\nSUA HOA DON\n");
    writeLog("Sua hoa don", "Bat dau sua hoa don");
    while (1) {
        printf("Nhap so hoa don can sua: ");
        fgets(buffer, sizeof(buffer), stdin);
        xoaXuongDong(buffer);

        if (strlen(buffer) == 0) {
            printf("Khong duoc de trong! Vui long nhap lai.\n");
            writeLog("Sua hoa don", "Nhap rong, yeu cau nhap lai.");
            continue;
        }

        if (sscanf(buffer, "%d%n", &hd.id, &n) != 1 || buffer[n] != '\0') {
            printf("Nhap so hoa don khong hop le! Vui long nhap lai.\n");
            writeLog("Sua hoa don", "So hoa don '%s' khong hop le.", buffer);
            continue;
        }
        writeLog("Sua hoa don", "Nhap so hoa don: HD%06d", hd.id);
        break;
    }

    FILE *fb = fopen(FILE_HD, "rb+");
    if (fb == NULL) {
        printf("Khong the mo file HD.BIN\n");
        writeLog("Sua hoa don", "Khong the mo file HD.BIN");
        return -1;
    }

    HoaDon temp;
    while (fread(&temp, sizeof(HoaDon), 1, fb)) {
        if (hd.id == temp.id) {
            found = 1;
            pos = ftell(fb) - sizeof(HoaDon);
            hd = temp;
            break;
        }
    }

    if (!found) {
        printf("Khong tim thay hoa don co so HD%06d\n", hd.id);
        writeLog("Sua hoa don", "Khong tim thay hoa don HD%06d", hd.id);
        fclose(fb);
        return 0;
    }

    printf("\nThong tin hien tai:\n");
    printf("So HD: HD%06d\n", hd.id);
    printf("Ngay HD: %s\n", hd.ngay_hd);
    printf("Tong tien: %.0f\n", hd.tong_tien);
    printf("Chiet khau: %.0f\n", hd.chiet_khau);
    printf("Thanh toan: %.0f\n", hd.tong_thanh_toan);
    
    writeLog("Sua hoa don", "Thong tin cu - Ngay: %s, Chiet khau: %f%%, Tong tien: %0f, Thanh toan: %0f",
             hd.ngay_hd, hd.chiet_khau, hd.tong_tien, hd.tong_thanh_toan);
             

    printf("\nNhap thong tin moi (de trong neu khong thay doi):\n");

    // Cap nhat ngay hoa don
    printf("Ngay hoa don (dd/mm/yyyy): ");
    fgets(buffer, sizeof(buffer), stdin);
    xoaXuongDong(buffer);
    if (strlen(buffer) > 0) {
        while (!kiemTraNgayHopLe(buffer)) {
            printf("Ngay khong hop le. Vui long nhap lai (dd/mm/yyyy): ");
            writeLog("Sua hoa don", "Ngay nhap '%s' khong hop le", buffer);

            fgets(buffer, sizeof(buffer), stdin);
            xoaXuongDong(buffer);
        }
        strcpy(hd.ngay_hd, buffer);
        writeLog("Sua hoa don", "Cap nhat ngay hoa don moi: %s", buffer);
    }

    // Cap nhat chiet khau
    while (1) {
        printf("Chiet khau (%%): ");
        fgets(buffer, sizeof(buffer), stdin);
        xoaXuongDong(buffer);

        if (strlen(buffer) == 0) {
        	writeLog("Sua hoa don", "Khong cap nhat chiet khau.");
            break;
        }

        loaiBoPhanTram(buffer);

        if (!kiemTraSoThuc(buffer)) {
            printf("Loi: Chiet khau phai la so thuc hop le.\n");
            writeLog("Sua hoa don", "Chiet khau '%s' khong phai so thuc.", buffer);
            continue;
        }

        float chietKhauMoi = atof(buffer);
        if (chietKhauMoi < 0 || chietKhauMoi > 100) {
            printf("Loi: Chiet khau phai trong khoang tu 0 den 100.\n");
            writeLog("Sua hoa don", "Chiet khau %.2f ngoai khoang hop le.", chietKhauMoi);
            continue;
        }

        hd.chiet_khau = chietKhauMoi;
        writeLog("Sua hoa don", "Cap nhat chiet khau moi: %.2f%%", chietKhauMoi);
        break;
    }

    hd.tong_thanh_toan = hd.tong_tien * (1 - hd.chiet_khau / 100.0);

    fseek(fb, pos, SEEK_SET);
    if (fwrite(&hd, sizeof(HoaDon), 1, fb) != 1) {
        printf("Loi khi cap nhat hoa don trong file.\n");
        writeLog("Sua hoa don", "Ghi lai hoa don vao file that bai.");
        fclose(fb);
        return -1;
    }

    fclose(fb);
    *outHD = hd;
    printf("Da cap nhat thong tin hoa don.\n");
    writeLog("Sua hoa don", "Cap nhat thanh cong HD%06d: Ngay: %s, Chiet khau: %.2f%%, Thanh toan: %.0f",
             hd.id, hd.ngay_hd, hd.chiet_khau, hd.tong_thanh_toan);
    return 1;
}

// Ham xoa hoa don  
int xoaHoaDon(HoaDon *outHD) {
	HoaDon hd;
    HoaDon temp;
    
    int found = 0;
    char buffer[50];
    int n = 0;
    
    printf("\nXOA HOA DON\n");
    while (1) {
    	printf("Nhap so hoa don can xoa: ");
    	fgets(buffer, sizeof(buffer), stdin);
    	xoaXuongDong(buffer);

    	if (strlen(buffer) == 0) {
        	printf("Khong duoc de trong! Vui long nhap lai.\n");
        	writeLog("Xoa hoa don", "Nhap rong, yeu cau nhap lai.");
        	continue;
    	}

    	if (sscanf(buffer, "%d%n", &hd.id, &n) != 1 || buffer[n] != '\0') {
        	printf("Nhap so hoa don khong hop le! Vui long nhap lai.\n");
        	writeLog("Xoa hoa don", "So hoa don '%s' khong hop le.", buffer);
        	continue;  
    	}
    	 writeLog("Xoa hoa don", "Nguoi dung nhap so hoa don: %d", hd.id);
    	break;  
	}

    // Kiem tra xem ton tai chi tiet hoa don nao ko
    FILE *fb = fopen(FILE_CTDH, "rb");
    if(fb == NULL) {
    	printf("Khong the mo file CTDH.BIN\n");
    	writeLog("Xoa hoa don", "Khong the mo file chi tiet don hang: %s", FILE_CTDH);
        return -1;
	}
        ChiTietDonHang cthd;
        while (fread(&cthd, sizeof(ChiTietDonHang), 1, fb)) {
            if (cthd.id == hd.id) {
                printf("Khong the xoa hoa don vi co chi tiet don hang lien quan.\n");
                writeLog("Xoa hoa don", "Khong xoa duoc hoa don HD%06d vi co lien ket voi chi tiet don hang.", hd.id);
                fclose(fb);
                return 0;
            }
        }
        fclose(fb);

    FILE *file = fopen(FILE_HD, "rb");
    if (file == NULL) {
        printf("Khong the mo file HD.BIN\n");
        writeLog("Xoa hoa don", "Khong the mo file hoa don: %s", FILE_HD);
        return -1;
    }

    FILE *tempFile = fopen("TEMP.BIN", "wb");
    if (tempFile == NULL) {
        printf("Khong the tao file tam\n");
        writeLog("Xoa hoa don", "Khong the tao file tam.");
        fclose(file);
        return -1;
    }

    while (fread(&temp, sizeof(HoaDon), 1, file)) {
        if (hd.id == temp.id) {
            found = 1;
        } else {
            fwrite(&temp, sizeof(HoaDon), 1, tempFile);
        }
    }

    fclose(file);
    fclose(tempFile);

    if (!found) {
        printf("Khong tim thay hoa don co so HD%06d\n", hd.id);
        writeLog("Xoa hoa don", "Khong tim thay hoa don HD%06d", hd.id);
        remove("TEMP.BIN");
    } else {
        remove(FILE_HD);
        rename("TEMP.BIN", FILE_HD);
        
        printf("Da xoa hoa don co so HD%06d\n", hd.id);
        writeLog("Xoa hoa don", "Da xoa hoa don HD%06d thanh cong.", hd.id);
    }
    return 1;
}

// Ham hien thi hoa don
int hienThiHoaDon() {
    printf("\nDANH SACH HOA DON\n");
    writeLog("Hien thi danh sach hoa don", "Bat dau hien thi danh sach hoa don.");
    
    FILE *fb = fopen(FILE_HD, "rb");
    if (fb == NULL) {
        printf("Khong the mo file HD.BIN\n");
        writeLog("Hien thi danh sach hoa don", "Khong mo duoc file HD.BIN.");
        return -1;
    }

    HoaDon hd;
    int dem = 0;
    
    printf("%-10s %-12s %-12s %-12s %-12s\n", 
           "So HD", "Ngay HD", "Tong tien", "Chiet khau", "Tong thanh toan");
    printf("------------------------------------------------------------------------------\n");
    
     writeLog("Hien thi danh sach hoa don", "%-10s %-12s %-12s %-12s %-12s",
             "So HD", "Ngay HD", "Tong tien", "Chiet khau", "Tong thanh toan");

	while (fread(&hd, sizeof(HoaDon), 1, fb)) {
    	printf("HD%06d   %-12s %-12.0f %-12.2f %-12.0f\n", 
        hd.id, hd.ngay_hd, hd.tong_tien, hd.chiet_khau, hd.tong_thanh_toan);
        
        writeLog("Hien thi danh sach hoa don", 
                 "HD%06d | Ngay: %s | Tong tien: %.0f | Chiet khau: %.2f | Thanh toan: %.0f", 
                 hd.id, hd.ngay_hd, hd.tong_tien, hd.chiet_khau, hd.tong_thanh_toan);
                 
    	dem++;
	}
	if (dem == 0) {
    	printf("(Khong co hoa don nao)\n");
    	writeLog("Hien thi danh sach hoa don", "Khong co hoa don nao trong file.");
	} else {
    	printf("------------------------------------------------------------------------------\n");
    	printf("Tong cong: %d hoa don\n", dem);
    	writeLog("Hien thi danh sach hoa don", "Tong cong: %d hoa don", dem);
	}
    fclose(fb);
    return dem;
}

// Ham tim kiem HD
int timKiemHoaDon() {
    char buffer[50];
    HoaDon hd;
    HoaDon temp;
    int found = 0;
    int n;
    
    ChiTietDonHang cthd;
    FILE *mhFile;
    MatHang mh;
    int coChiTiet = 0;
    
    writeLog("Tim kiem hoa don - Bat dau", NULL);
    printf("\nTIM KIEM HOA DON\n");
    while (1) {
    	printf("Nhap so hoa don: ");
    	fgets(buffer, sizeof(buffer), stdin);
    	xoaXuongDong(buffer);

    	if (strlen(buffer) == 0) {
        	printf("Khong duoc de trong! Vui long nhap lai.\n");
        	writeLog("Loi nhap", "So hoa don bi de trong");
        	continue;
    	}

    	if (sscanf(buffer, "%d%n", &hd.id, &n) != 1 || buffer[n] != '\0') {
        	printf("Nhap so hoa don khong hop le! Vui long nhap lai.\n");
        	writeLog("Loi nhap", "So hoa don khong hop le: %s", buffer);
        	continue;  
    	}
    	break;  
	}

    FILE *file = fopen("HD.BIN", "rb");
    if (file == NULL) {
        printf("Khong the mo file HD.BIN\n");
        writeLog("Loi mo file", "Khong the mo file HD.BIN");
        return -1;
    }

    while (fread(&temp, sizeof(HoaDon), 1, file)) {
        if (hd.id == temp.id) {
            found = 1;
            hd = temp;
            printf("\nTHONG TIN HOA DON\n");
            printf("So HD: HD%06d\n", hd.id);
            printf("Ngay HD: %s\n", hd.ngay_hd);
            printf("Tong tien: %.0f\n", hd.tong_tien);
            printf("Chiet khau: %.2f\n", hd.chiet_khau);
            printf("Thanh toan: %.0f\n", hd.tong_thanh_toan);
            writeLog("Tim thay hoa don", "So HD: HD%06d - Ngay: %s", hd.id, hd.ngay_hd);
            break;
        }
    }
    fclose(file);

    if (!found) {
        printf("Khong tim thay hoa don co so %d\n", hd.id);
        writeLog("Ket qua tim kiem", "Khong tim thay hoa don: %d", hd.id);
        
        return -1;
    }

	// Hien thi chi tiet hoa don
	mhFile = fopen(FILE_MH, "rb");
    if (mhFile == NULL) {
        printf("Khong the mo file mat hang.\n");
        writeLog("Loi mo file", "Khong the mo file mat hang: %s", FILE_MH);
        return -1;
    }
    
    FILE *ctFile = fopen(FILE_CTDH, "rb");
    if (ctFile == NULL) {
        printf("Khong co chi tiet don hang nao.\n");
        writeLog("Thong bao", "Khong co chi tiet don hang nao.");
        fclose(mhFile);
        return -1;
    }

    printf("\nCHI TIET HOA DON\n");
    printf("%-10s %-20s %10s %10s %12s\n", 
           "Ma MH", "Ten MH", "So luong", "Don gia", "Thanh tien");
    printf("----------------------------------------------------\n");

    while (fread(&cthd, sizeof(ChiTietDonHang), 1, ctFile)) {
        if (cthd.id == hd.id) {
            coChiTiet = 1;
            int coMaMH = 0;
            // Lay ma mat hang
            rewind(mhFile);
            while (fread(&mh, sizeof(MatHang), 1, mhFile)) {
                if (strcmp(mh.ma_mh, cthd.ma_mh) == 0) {
                    coMaMH = 1;
                    break;
                }
            }
            if (!coMaMH) {
                strcpy(mh.ten_mh, "Khong ro");
            }
            printf("%-10s %-20s %10d %10d %12.0f\n", 
            cthd.ma_mh, mh.ten_mh, cthd.so_luong, cthd.don_gia, cthd.thanh_tien);
            writeLog("Chi tiet don hang", "Ma MH: %s, SL: %d, DON GIA: %d, THANH TIEN: %.0f",
                     cthd.ma_mh, cthd.so_luong, cthd.don_gia, cthd.thanh_tien);
        }
    }

    if (!coChiTiet) {
        printf("Khong co chi tiet don hang nao.\n");
        writeLog("Thong bao", "Khong co chi tiet don hang nao cho HD%06d", hd.id);
    }

    fclose(ctFile);
    fclose(mhFile);
    writeLog("Tim kiem hoa don - Ket thuc", "Hoan tat tim kiem HD%06d", hd.id);
    return 1;
}

// Ham hien thi hoa don day du
int hienThiHoaDonDayDu() {
    char buffer[50];
    HoaDon hd;
    int n=0;
    
    HoaDon temp;
    int found = 0;
    
    writeLog("Hien thi hoa don day du - Bat dau", NULL);
    printf("\nHIEN THI HOA DON DAY DU\n");
    
    while (1) {
    	printf("Nhap so hoa don: ");
    	fgets(buffer, sizeof(buffer), stdin);
    	xoaXuongDong(buffer);

    	if (strlen(buffer) == 0) {
        	printf("Khong duoc de trong! Vui long nhap lai.\n");
        	writeLog("Loi nhap", "So hoa don bi de trong");
        	continue;
    	}

    	if (sscanf(buffer, "%d%n", &hd.id, &n) != 1 || buffer[n] != '\0') {
        	printf("Nhap so hoa don khong hop le! Vui long nhap lai.\n");
        	writeLog("Loi nhap", "So hoa don khong hop le: %s", buffer);
        	continue;  
    	}
    	break;  
	}

    // Tìm hóa don
    FILE *hdFile = fopen(FILE_HD, "rb");
    if (hdFile == NULL) {
        printf("Khong the mo file HD.BIN\n");
        writeLog("Loi mo file", "Khong the mo file: %s", FILE_HD);
        return -1;
    }

    while (fread(&temp, sizeof(HoaDon), 1, hdFile)) {
        if (hd.id == temp.id) {
            found = 1;
            hd = temp;
            break;
        }
    }

    fclose(hdFile);

    if (!found) {
        printf("Khong tim thay hoa don co so HD%06d\n", hd.id);
        writeLog("Ket qua", "Khong tim thay hoa don: HD%06d", hd.id);
        return 0;
    }

    // Hien thi hoa don
    printf("\n=========================================================\n");
    printf("                HOA DON BAN HANG\n");
    printf("===========================================================\n");
    printf("So HD: HD%06d Ngay: %s\n", hd.id, hd.ngay_hd);
    printf("-----------------------------------------------------------\n");
    printf("%-5s %-20s %-8s %-10s %-12s\n", 
           "STT", "Ten mat hang", "SL", "Don gia", "Thanh tien");
    printf("-----------------------------------------------------------\n");

    // Hien thi CTHD
    FILE *mhFile = fopen(FILE_MH, "rb");
    if (mhFile == NULL) {
        printf("Khong the mo file mat hang.\n");
        writeLog("Loi mo file", "Khong the mo file: %s", FILE_MH);
        return -1;
    }
    
    FILE *ctFile = fopen(FILE_CTDH, "rb");
    if (ctFile == NULL) {
        printf("Khong co chi tiet don hang nao.\n");
        writeLog("Thong bao", "Khong co chi tiet don hang.");

        fclose(mhFile);
        return -1;
    }

    ChiTietDonHang cthd;
    MatHang mh;
    int stt = 1;
    float tongTien = 0;
    int coChiTiet = 0;

    
    while (fread(&cthd, sizeof(ChiTietDonHang), 1, ctFile)) {
        if (cthd.id == hd.id) {
            coChiTiet = 1;
            int coMaMH = 0;
            // Lay ten mat hang
            rewind(mhFile);
            while (fread(&mh, sizeof(MatHang), 1, mhFile)) {
                if (strcmp(mh.ma_mh, cthd.ma_mh) == 0) {
                    coMaMH = 1;
                    break;
                }
            }
            if (!coMaMH) {
                strcpy(mh.ten_mh, "Khong ro");
            }
            printf("%-5d %-20s %-8d %-10d %-12.0f\n", 
                   stt++, mh.ten_mh, cthd.so_luong, cthd.don_gia, cthd.thanh_tien);
                   
            tongTien += cthd.thanh_tien;
            
            writeLog("Chi tiet", "MH: %s, SL: %d, DG: %d, THANH TIEN: %.0f",
                     cthd.ma_mh, cthd.so_luong, cthd.don_gia, cthd.thanh_tien);
        }
    }
    fclose(ctFile);
    fclose(mhFile);
    
    if (!coChiTiet) {
        printf("Khong co chi tiet don hang nao.\n");
        writeLog("Thong bao", "Khong co chi tiet don hang cho HD%06d", hd.id);
    }

    printf("------------------------------------------------------------\n");
    printf("%45s %12.0f\n", "Tong tien:", tongTien);
    printf("%45s %12.2f\n", "Chiet khau:", hd.chiet_khau);
    printf("%45s %12.0f\n", "Thanh toan:", hd.tong_thanh_toan);
    printf("============================================================\n");
    
    printf("Chi tiet don hang da duoc hien thi.\n");
    writeLog("Hien thi hoa don day du - Ket thuc", "HD%06d", hd.id);
        
    return 1;
}



