#include "ctdh.h"
#include "utils.h"
#include "define.h"

/* Cac ham quan ly chi tiet hoa don */
int themCTDH(ChiTietDonHang *outCTDH){
    ChiTietDonHang cthd;
    char buffer[50];
    
    HoaDon hd;
    int hdTonTai = 0;
    
    MatHang mh;
    int mhTonTai = 0;
    
    FILE *file = fopen(FILE_CTDH, "ab+");
    if (file == NULL) {
        printf("Khong the mo file CTDH.BIN\n");
        writeLog("Them chi tiet don hang - Loi", "Khong mo duoc file CTDH.BIN");
        return -1;
    }

    printf("\nTHEM CHI TIET DON HANG\n");
    writeLog("Them chi tiet don hang", "Bat dau thêm chi tiet don hang moi");
	
	while (1) {
    printf("Nhap so hoa don: ");
    fgets(buffer, sizeof(buffer), stdin);
    xoaXuongDong(buffer);  

    int n = 0;
    if (sscanf(buffer, "%d%n", &cthd.id, &n) == 1 && buffer[n] == '\0') {
    	writeLog("Them chi tiet don hang", "Nguoi dung nhap so hoa don: %d", cthd.id);
        break;
    } else {
        printf("Nhap so hoa don khong hop le! Vui long nhap lai.\n");
        writeLog("Them chi tiet don hang", "Nhap sai dinh dang so hoa don: '%s'", buffer);
    }
}

    // Kiem tra HD co ton tai ko
    FILE *hdFile = fopen(FILE_HD, "rb");
    if (hdFile == NULL) {
        printf("Khong the mo file HD.BIN\n");
        writeLog("Them chi tiet don hang", "Loi: Khong mo duoc file HD.BIN");
        fclose(file);
        return -1;
    }

    while (fread(&hd, sizeof(HoaDon), 1, hdFile)) {
        if (hd.id == cthd.id) {
            hdTonTai = 1;
            break;
        }
    }
    fclose(hdFile);

    if (!hdTonTai) {
        printf("Hoa don HD%06d khong ton tai.\n", cthd.id);
        writeLog("Them chi tiet don hang", "Hoa don HD%06d khong ton tai", cthd.id);
        fclose(file);
        return 0;
    }


     while (1) {
        nhapChuoiCoGioiHan("Nhap ma mat hang (Dinh dang: MHxxxxx): ", cthd.ma_mh, MAX_MA_MH);

        if (!kiemTraDinhDangMaMH(cthd.ma_mh)) {
            printf("Loi: Ma mat hang khong dung dinh dang. Vui long nhap lai (VD: MH12345).\n");
            writeLog("Them chi tiet don hang", "Ma mat hang '%s' sai dinh dang", cthd.ma_mh);
            continue;
        }
        writeLog("Them chi tiet don hang", "Nguoi dung nhap ma mat hang: %s", cthd.ma_mh);
        break;
    }

    // Kiem tra MH ton tai ko va lay don gia
    FILE *mhFile = fopen(FILE_MH, "rb");
    if (mhFile == NULL) {
        printf("Khong the mo file MH.BIN\n");
        writeLog("Them chi tiet don hang", "Loi: Khong mo duoc file MH.BIN");
        fclose(file);
        return -1;
    }

    while (fread(&mh, sizeof(MatHang), 1, mhFile)) {
        if (strcmp(mh.ma_mh, cthd.ma_mh) == 0) {
            mhTonTai = 1;
            cthd.don_gia = mh.don_gia;
            break;
        }
    }
    fclose(mhFile);

    if (!mhTonTai) {
        printf("Mat hang %s khong ton tai.\n", cthd.ma_mh);
         writeLog("Them chi tiet don hang", "Mat hang %s khong ton tai", cthd.ma_mh);
        fclose(file);
        return 0;
    }

    // Kiem tra trung CTDH
    ChiTietDonHang temp;
    int trung = 0;
    rewind(file);
    while (fread(&temp, sizeof(ChiTietDonHang), 1, file)) {
        if ((temp.id == cthd.id) && strcmp(temp.ma_mh, cthd.ma_mh) == 0) {
            trung = 1;
            break;
        }
    }

    if (trung) {
        printf("Chi tiet don hang da ton tai.\n");
        writeLog("Them chi tiet don hang", "CTDH voi HD%06d va MH %s da ton tai", cthd.id, cthd.ma_mh);
        fclose(file);
        return 0;
    }

    cthd.so_luong = kiemTraDinhDangSoNguyen("Nhap so luong: ", 1);
    writeLog("Them chi tiet don hang", "Nguoi dung nhap so luong: %d", cthd.so_luong);
    
    // Kiem tra so luong MH (sau khi them...)
    mhFile = fopen(FILE_MH, "rb+");
    if (mhFile == NULL) {
        printf("Khong the mo file MH.BIN\n");
        writeLog("Them chi tiet don hang", "Loi: Khong mo duoc file MH.BIN de cap nhat");
        fclose(file);
        return -1;
    }

    while (fread(&mh, sizeof(MatHang), 1, mhFile)) {
        if (strcmp(mh.ma_mh, cthd.ma_mh) == 0) {
            if (mh.so_luong < cthd.so_luong) {
                printf("So luong ton kho khong du. Chi con %d\n", mh.so_luong);
                writeLog("Them chi tiet don hang", "Khong du hang: Con %d, yeu cau %d", mh.so_luong, cthd.so_luong);
                fclose(mhFile);
                fclose(file);
                return 0;
            }
            
            // Cap nhat so luong
            mh.so_luong -= cthd.so_luong;
            fseek(mhFile, -sizeof(MatHang), SEEK_CUR);
            fwrite(&mh, sizeof(MatHang), 1, mhFile);
            break;
        }
    }
    fclose(mhFile);

    // Tinh tong tien
    cthd.thanh_tien = cthd.so_luong * cthd.don_gia;
    
     writeLog("Them chi tiet don hang", "Them CTDH thanh cong: HD%06d, MH %s, SL %d, Don gia %d, Thanh tien %.0f", 
             cthd.id, cthd.ma_mh, cthd.so_luong, cthd.don_gia, cthd.thanh_tien);

    // Them CTDH
    fwrite(&cthd, sizeof(ChiTietDonHang), 1, file);
    fclose(file);

    // Cap nhat thong tin trong hoa don
    hdFile = fopen(FILE_HD, "rb+");
    if (hdFile == NULL) {
        printf("Khong the mo file HD.BIN\n");
        writeLog("Them chi tiet don hang", "Loi: Khong mo duoc file HD.BIN de cap nhat tong tien");
        return -1;
    }

    while (fread(&hd, sizeof(HoaDon), 1, hdFile)) {
        if (hd.id == cthd.id) {
        	writeLog("DEBUG", "Hoa don truoc cap nhat: tong_tien = %.0f, chiet_khau = %.2f", hd.tong_tien, hd.chiet_khau);

            hd.tong_tien += cthd.thanh_tien;
            hd.tong_thanh_toan = hd.tong_tien * (1 - hd.chiet_khau/100.0);
            
            writeLog("DEBUG", "Sau khi cap nhat: tong_tien = %.0f, Tong thanh_toan = %.0f", hd.tong_tien, hd.tong_thanh_toan);
            
            /*long pos = ftell(hdFile) - sizeof(HoaDon);
			fseek(hdFile, pos, SEEK_SET);
			fwrite(&hd, sizeof(HoaDon), 1, hdFile); */

            fseek(hdFile, -sizeof(HoaDon), SEEK_CUR);
            fwrite(&hd, sizeof(HoaDon), 1, hdFile);
            writeLog("Them chi tiet don hang", "Cap nhat hoa don HD%06d: Tong tien = %.0f, Tong thanh toan = %.0f",
                     hd.id, hd.tong_tien, hd.tong_thanh_toan);
            break;
        }
    }
    fclose(hdFile);

    printf("Da them chi tiet don hang thanh cong.\n");
    return 1;
}

// Ham sua CTDH
int suaCTDH(ChiTietDonHang *outCTDH) {
	HoaDon hd;
    ChiTietDonHang cthd;
    ChiTietDonHang temp;
    char buffer[50];
    
    int found = 0;
    long pos = 0;
    int n=0;
    
    printf("\nSUA CHI TIET DON HANG\n");
    writeLog("Sua chi tiet don hang", "Bat dau sua chi tiet don hang");
	while (1) {
    printf("Nhap so hoa don: ");
    fgets(buffer, sizeof(buffer), stdin);
    xoaXuongDong(buffer);

    if (sscanf(buffer, "%d%n", &cthd.id, &n) == 1 && buffer[n] == '\0') {
        break; 
    } else {
        printf("Nhap so hoa don khong hop le! Vui long nhap lai.\n");
        writeLog("Loi", "Nhap so hoa don khong hop le: %s", buffer);
    }
}
	
    while (1) {
        nhapChuoiCoGioiHan("Nhap ma mat hang (Dinh dang: MHxxxxx): ", cthd.ma_mh, MAX_MA_MH);

        if (!kiemTraDinhDangMaMH(cthd.ma_mh)) {
            printf("Loi: Ma mat hang khong dung dinh dang. Vui long nhap lai (VD: MH12345).\n");
            writeLog("Loi", "Ma mat hang sai dinh dang: %s", cthd.ma_mh);
            continue;
        }
        break;
    }

    FILE *file = fopen(FILE_CTDH, "rb+");
    if (file == NULL) {
        printf("Khong the mo file CTHD.BIN\n");
        writeLog("Loi", "Khong the mo file %s", FILE_CTDH);
        return -1;
    }

    while (fread(&temp, sizeof(ChiTietDonHang), 1, file)) {
        if ((cthd.id == temp.id) && strcmp(cthd.ma_mh, temp.ma_mh) == 0) {
            found = 1;
            pos = ftell(file) - sizeof(ChiTietDonHang);
            cthd = temp;
            break;
        }
    }

    if (!found) {
        printf("Khong tim thay chi tiet don hang.\n");
        writeLog("Loi", "Khong tim thay CTHD voi SoHD=HD%06d, MaMH=%s", cthd.id, cthd.ma_mh);
        fclose(file);
        return -1;
    }

    printf("\nThong tin hien tai:\n");
    printf("So HD: HD%06d\n", cthd.id);
    printf("Ma MH: %s\n", cthd.ma_mh);
    printf("So luong: %d\n", cthd.so_luong);
    printf("Don gia: %d\n", cthd.don_gia);
    printf("Thanh tien: %.0f\n", cthd.thanh_tien);

    // Xu ly so luong (sau khi sua CTDH)
    int soLuongCu = cthd.so_luong;
    float thanhTienCu = cthd.thanh_tien;

    printf("\nNhap thong tin moi:\n");
	
	int soLuongMoi = kiemTraDinhDangSoNguyen("So luong mua: ", 1);
	
	if (soLuongMoi == soLuongCu) {
    	printf("So luong khong thay doi. Khong cap nhat.\n");
    	writeLog("Thong bao", "So luong khong thay doi: %d", soLuongMoi);
    	fclose(file);
    	return 0;
	}
        
        // Kiem tra so luong trong kho
        FILE *mhFile = fopen(FILE_MH, "rb+");
        if (mhFile == NULL) {
            printf("Khong the mo file MH.BIN\n");
            writeLog("Loi", "Khong the mo file %s", FILE_MH);
            fclose(file);
            return;
        }

        MatHang mh;
        int mhTonTai = 0;
        while (fread(&mh, sizeof(MatHang), 1, mhFile)) {
            if (strcmp(mh.ma_mh, cthd.ma_mh) == 0) {
                mhTonTai = 1;
                int soLuongThayDoi = soLuongMoi - soLuongCu;
                if (mh.so_luong < soLuongThayDoi) {
                    printf("So luong ton kho khong du. Chi con %d\n", mh.so_luong);
                    writeLog("Loi", "So luong ton kho (%d) khong du", mh.so_luong);
                    fclose(mhFile);
                    fclose(file);
                    return 0;
                }
                
                // Cap nhat so luong 
                mh.so_luong -= soLuongThayDoi;
                fseek(mhFile, -sizeof(MatHang), SEEK_CUR);
                fwrite(&mh, sizeof(MatHang), 1, mhFile);
                writeLog("Cap nhat kho", "Da tru %d kho MH %s. Con lai: %d", soLuongThayDoi, mh.ma_mh, mh.so_luong);
                break;
            }
        }
        fclose(mhFile);
        
        if (!mhTonTai) {
            printf("Mat hang khong ton tai.\n");
            writeLog("Loi", "Mat hang khong ton tai: %s", cthd.ma_mh);
            fclose(file);
            return 0;
        }
        
        cthd.so_luong = soLuongMoi;
        cthd.thanh_tien = cthd.so_luong * cthd.don_gia;

    fseek(file, pos, SEEK_SET);
    fwrite(&cthd, sizeof(ChiTietDonHang), 1, file);
    fclose(file);
	
	writeLog("Cap nhat CTHD", "SoHD=HD%06d, MaMH=%s, SL: %d -> %d, ThanhTien: %.2f -> %.2f",
             cthd.id, cthd.ma_mh, soLuongCu, soLuongMoi, thanhTienCu, cthd.thanh_tien);
             
    // Cap nhat thong tin HD
    if (soLuongMoi != soLuongCu) {
        FILE *hdFile = fopen("HD.BIN", "rb+");
        if (hdFile == NULL) {
            printf("Khong the mo file HD.BIN\n");
            writeLog("Loi", "Khong the mo file HD.BIN");
            return -1;
        }
        
        while (fread(&hd, sizeof(HoaDon), 1, hdFile)) {
            if (hd.id == cthd.id) {
                hd.tong_tien += (cthd.thanh_tien - thanhTienCu);
                hd.tong_thanh_toan = hd.tong_tien * (1 - hd.chiet_khau/100.0);
                fseek(hdFile, -sizeof(HoaDon), SEEK_CUR);
                fwrite(&hd, sizeof(HoaDon), 1, hdFile);
                writeLog("Cap nhat HoaDon", "HD%06d: TongTien %.2f, ThanhToan %.2f -> %.2f",
                     hd.id, hd.tong_tien, hd.tong_thanh_toan);
                break;
            }
        }
        fclose(hdFile);
    }

    printf("Da cap nhat chi tiet don hang.\n");
    writeLog("Hoan thanh", "Da cap nhat chi tiet don hang thanh cong.");
    return 1;
}

// Ham xoa CTDH
int xoaCTDH(ChiTietDonHang *outCTDH) {
    char buffer[50];
    ChiTietDonHang cthd;
    int n = 0;
    
    ChiTietDonHang temp;  
    int found = 0;
    float thanhTien = 0;
    
    MatHang mh;
    HoaDon hd;
    
    printf("\nXOA CHI TIET DON HANG\n");
     writeLog("Xoa CTDH", "Bat dau xoa chi tiet don hang");
    
    while (1) {
    printf("Nhap so hoa don: ");
    fgets(buffer, sizeof(buffer), stdin);
    xoaXuongDong(buffer);

    if (sscanf(buffer, "%d%n", &cthd.id, &n) == 1 && buffer[n] == '\0') {
        break; 
    } else {
        printf("Nhap so hoa don khong hop le! Vui long nhap lai.\n");
        writeLog("Loi", "Nhap sai so hoa don: %s", buffer);
    }
}
	
	while (1) {
        nhapChuoiCoGioiHan("Nhap ma mat hang (Dinh dang: MHxxxxx): ", cthd.ma_mh, MAX_MA_MH);

        if (!kiemTraDinhDangMaMH(cthd.ma_mh)) {
            printf("Loi: Ma mat hang khong dung dinh dang. Vui long nhap lai (VD: MH12345).\n");
            writeLog("Loi", "Ma mat hang sai dinh dang: %s", cthd.ma_mh);
            continue;
        }
        
        writeLog("Xoa CTDH", "Nhap ma mat hang: %s", cthd.ma_mh);
        break;
    }
    

    FILE *file = fopen(FILE_CTDH, "rb");
    if (file == NULL) {
        printf("Khong the mo file CTHD.BIN\n");
        writeLog("Loi", "Khong mo duoc file CTHD.BIN");
        return -1;
    }

    FILE *tempFile = fopen("TEMP.BIN", "wb");
    if (tempFile == NULL) {
        printf("Khong the tao file tam\n");
        writeLog("Loi", "Khong tao duoc file tam");
        fclose(file);
        return -1;
    }

    while (fread(&temp, sizeof(ChiTietDonHang), 1, file)) {
        if (temp.id ==  cthd.id && strcmp(cthd.ma_mh, temp.ma_mh) == 0) {
            found = 1;
            cthd = temp;
            thanhTien = cthd.thanh_tien;
        } else {
            fwrite(&temp, sizeof(ChiTietDonHang), 1, tempFile);
        }
    }

    fclose(file);
    fclose(tempFile);

    if (!found) {
        printf("Khong tim thay chi tiet don hang.\n");
        writeLog("Xoa CTDH", "Khong tim thay CTHD voi HD%06d va MH %s", cthd.id, cthd.ma_mh);
        remove("TEMP.BIN");
    } else {
        remove("CTHD.BIN");
        rename("TEMP.BIN", FILE_CTDH);
        printf("Da xoa chi tiet don hang.\n");
        
        writeLog("Xoa CTDH", "Da xoa CTHD HD%06d, MH %s, SL %d, Thanh tien %.0f", 
             cthd.id, cthd.ma_mh, cthd.so_luong, cthd.thanh_tien);

        // Cap nhat so luong
        FILE *mhFile = fopen(FILE_MH, "rb+");
        if (mhFile == NULL) {
            printf("Khong the mo file MH.BIN\n");
            return -1;
        }

        while (fread(&mh, sizeof(MatHang), 1, mhFile)) {
            if (strcmp(mh.ma_mh, cthd.ma_mh) == 0) {
                mh.so_luong += cthd.so_luong;
                fseek(mhFile, -sizeof(MatHang), SEEK_CUR);
                fwrite(&mh, sizeof(MatHang), 1, mhFile);
                break;
            }
        }
        fclose(mhFile);

        // Cap nhat tong tien trong hoa don
        FILE *hdFile = fopen(FILE_HD, "rb+");
        if (hdFile == NULL) {
            printf("Khong the mo file HD.BIN\n");
            writeLog("Loi", "Khong mo duoc file HD.BIN de cap nhat hoa don");
            return -1;
        }

        while (fread(&hd, sizeof(HoaDon), 1, hdFile)) {
            if (hd.id == cthd.id) {
                hd.tong_tien -= thanhTien;
                hd.tong_thanh_toan = hd.tong_tien * (1 - hd.chiet_khau/100.0);
                fseek(hdFile, -sizeof(HoaDon), SEEK_CUR);
                fwrite(&hd, sizeof(HoaDon), 1, hdFile);
                break;
            }
        }
        fclose(hdFile);
        }
        writeLog("Xoa CTDH", "Hoan thanh xoa chi tiet don hang");
		return 1;
		
}

int hienThiCTDH() {
	ChiTietDonHang cthd;
	int count;
	
    printf("\nDANH SACH CHI TIET DON HANG\n");
    FILE *file = fopen(FILE_CTDH, "rb");
    if (file == NULL) {
        printf("Khong the mo file CTHD.BIN\n");
        writeLog("Loi mo file", "Khong the mo file %s de hien thi chi tiet don hang", FILE_CTDH);
        return -1;
    }

    printf("%-10s %-10s %-10s %-10s %-12s\n", 
           "So HD", "Ma MH", "So luong", "Don gia", "Thanh tien");
    printf("------------------------------------------------\n");

    while (fread(&cthd, sizeof(ChiTietDonHang), 1, file)) {
        printf("HD%06d %-10s %10d %10d %12.0f\n", 
               cthd.id, cthd.ma_mh, cthd.so_luong, cthd.don_gia, cthd.thanh_tien);
        
		count++; 
        writeLog("Chi tiet", "HD%06d | %s | SL: %d | DG: %d | Thanh tien: %.0f",
         cthd.id, cthd.ma_mh, cthd.so_luong, cthd.don_gia, cthd.thanh_tien);

    }

    fclose(file);
    writeLog("Hien thi CTHD", "Da hien thi %d chi tiet don hang tu file %s", count, FILE_CTDH);
    return 1;
}
