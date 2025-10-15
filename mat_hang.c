#include "mat_hang.h"
#include "utils.h"
#include "define.h"

/* Cac ham quan ly mat hang */
// Ham nhap thong tin mat hang moi
void nhapThongTinMatHang(MatHang *mh, const char *ma_mh) {
    strcpy(mh->ma_mh, ma_mh);

    nhapChuoiCoGioiHan("Nhap ten mat hang: ", mh->ten_mh, MAX_TEN_MH);
    while(1) {
    	nhapChuoiCoGioiHan("Nhap don vi: ", mh->don_vi, MAX_DON_VI);
    	if(containsDigit(mh->don_vi)) {
    		printf("Loi: Vui long nhap lai dung dinh dang.\n");
    		continue;
		}
		break;
	}

    mh->don_gia = kiemTraDinhDangSoNguyen("Nhap don gia: ", 0);  
	mh->so_luong = kiemTraDinhDangSoNguyen("Nhap so luong: ", 0); 
}

// Ham nhap them so luong cho mat hang da ton tai
void nhapThemHang(const char *ma_mh) {	
    MatHang mh;
    long pos;
    int found = 0;
    FILE *fb = fopen(FILE_MH, "rb+");
    
    if (!fb) {
        printf("Khong the mo file MH.BIN\n");
        return;
    }

    while (fread(&mh, sizeof(mh), 1, fb) == 1) {
        if (strcmp(mh.ma_mh, ma_mh) == 0) {
            found = 1;
            pos = ftell(fb) - sizeof(mh);
            break;
        }
    }

    if (!found) {
        printf("Khong tim thay ma mat hang: %s\n", ma_mh);
    } else {
    	printf("Mat hang da ton tai!\n");
        printf("Mat hang: %s - %s\nSo luong hien tai: %d\n",
               mh.ma_mh, mh.ten_mh, mh.so_luong);
        char c;
        printf("Ban co muon nhap them so luong? (y/n): ");
        scanf(" %c", &c);
        if (tolower((unsigned char)c) == 'y') {
        	int sl = kiemTraDinhDangSoNguyen("Nhap so luong them: ", 1);
                mh.so_luong += sl;
                fseek(fb, pos, SEEK_SET);
                fwrite(&mh, sizeof(mh), 1, fb);
                printf("Cap nhat thanh cong. So luong moi: %d\n", mh.so_luong);
        } else {
            printf("Bo qua cap nhat.\n");
        }
    }

    fclose(fb);
}

// Ham them mat hang moi vao file
/* void themMatHang() {
    FILE *fb;
    MatHang mh;

    while (1) {
        nhapChuoiCoGioiHan("Nhap ma mat hang (Dinh dang: MHxxxxx): ", mh.ma_mh, MAX_MA_MH);

        if (!kiemTraDinhDangMaMH(mh.ma_mh)) {
            printf("Loi: Ma mat hang khong dung dinh dang. Vui long nhap lai (VD: MH12345).\n");
            continue;
        }
        break;
    }

    fb = fopen(FILE_MH, "rb");
    if (fb != NULL) {
        MatHang temp;
        while (fread(&temp, sizeof(MatHang), 1, fb)) {
            if (strcmp(temp.ma_mh, mh.ma_mh) == 0) {
                fclose(fb);
                nhapThemHang(temp.ma_mh);
                return;
            }
        }
        fclose(fb);
    } else {
        printf("File MH.BIN chua ton tai. Se tao moi va them mat hang dau tien.\n");
    }

    nhapThongTinMatHang(&mh, mh.ma_mh);
    
    fb = fopen(FILE_MH, "ab");
    if (fb == NULL) {
        printf("Khong the mo file MH.BIN de ghi du lieu.\n");
        return;
    }

    if (fwrite(&mh, sizeof(MatHang), 1, fb) != 1) {
        printf("Loi khi ghi mat hang vao file.\n");
    } else {
        printf("Da them mat hang thanh cong.\n");
    }

    fclose(fb);
}

*/
int themMatHang(MatHang *outMH) {
    FILE *fb;
    MatHang mh;

    while (1) {
        nhapChuoiCoGioiHan("Nhap ma mat hang (Dinh dang: MHxxxxx): ", mh.ma_mh, MAX_MA_MH);
        writeLog("Them mat hang - Nhap ma mat hang", "%s", mh.ma_mh);

        if (!kiemTraDinhDangMaMH(mh.ma_mh)) {
            printf("Loi: Ma mat hang khong dung dinh dang. Vui long nhap lai (VD: MH12345).\n");
            writeLog("Them mat hang - Loi", "Ma mat hang khong dung dinh dang: %s", mh.ma_mh);
            continue;
        }
        break;
    }

    fb = fopen(FILE_MH, "rb");
    if (fb != NULL) {
        MatHang temp;
        while (fread(&temp, sizeof(MatHang), 1, fb)) {
            if (strcmp(temp.ma_mh, mh.ma_mh) == 0) {
                fclose(fb);
                nhapThemHang(temp.ma_mh);
                 writeLog("Them mat hang", "Ma mat hang da ton tai: %s", temp.ma_mh);
                return 0; 
            }
        }
        fclose(fb);
    } else {
        printf("File MH.BIN chua ton tai. Se tao moi va them mat hang dau tien.\n");
        writeLog("Them mat hang", "File MH.BIN chua ton tai. Tao moi file.");
    }

    nhapThongTinMatHang(&mh, mh.ma_mh);
    writeLog("Them mat hang - Thong tin mat hang", "Ten: %s, Gia: %d, So luong: %d",
             mh.ten_mh, mh.don_gia, mh.so_luong);
    

    fb = fopen(FILE_MH, "ab");
    if (fb == NULL) {
        printf("Khong the mo file MH.BIN de ghi du lieu.\n");
        writeLog("Them mat hang - Loi", "Khong mo duoc file MH.BIN de ghi.");
        return -1;
    }

    if (fwrite(&mh, sizeof(MatHang), 1, fb) != 1) {
        fclose(fb);
        printf("Loi khi ghi mat hang vao file.\n");
        writeLog("Them mat hang - Loi", "Loi khi ghi mat hang vao file.");
        return -1;
    }

    fclose(fb);

    *outMH = mh;  
    printf("Da them mat hang thanh cong.\n");
    printf("Nhan phim bat ky de tiep tuc...");
	getch();
    writeLog("Them mat hang", "Them mat hang thanh cong: %s", mh.ma_mh);
    return 1;  
}

// Ham sua mat hang
int suaMatHang(MatHang *outMH) {
	MatHang mh;
    int found = 0;
    long pos = 0;
    
    printf("\nSUA MAT HANG\n");
    while (1) {
        nhapChuoiCoGioiHan("Nhap ma mat hang (Dinh dang: MHxxxxx): ", mh.ma_mh, MAX_MA_MH);
        writeLog("Sua mat hang - Nhap ma mat hang", "%s", mh.ma_mh);

        if (!kiemTraDinhDangMaMH(mh.ma_mh)) {
            printf("Loi: Ma mat hang khong dung dinh dang. Vui long nhap lai (VD: MH12345).\n");
            writeLog("Sua mat hang - Loi", "Ma mat hang khong dung dinh dang: %s", mh.ma_mh);
            continue;
        }
        break;
    }

    FILE *fb = fopen(FILE_MH, "rb+");
    if (fb == NULL) {
    	printf("Khong the mo file MH.BIN\n");
    	writeLog("Sua mat hang - Loi", "Khong mo duoc file MH.BIN de ghi.");
    	return -1;
	}

        MatHang temp;
        while (fread(&temp, sizeof(MatHang), 1, fb)) {
            if (strcmp(temp.ma_mh, mh.ma_mh) == 0) {
                found = 1;
            	pos = ftell(fb) - sizeof(MatHang);
            	mh = temp;
            	writeLog("Sua mat hang - Tim thay", "Thong tin hien tai: Ten: %s, Don vi: %s, Don gia: %d, So luong: %d",
                     mh.ten_mh, mh.don_vi, mh.don_gia, mh.so_luong);
            	break;
            }
        }
    
    if (!found) {
        printf("Khong tim thay mat hang co ma so %s\n", mh.ma_mh);
        writeLog("Sua mat hang - Loi", "Khong tim thay ma mat hang: %s", mh.ma_mh);
        fclose(fb);
        return -1;
    }

    printf("\nThong tin hien tai:\n");
    printf("Ma so: %s\n", mh.ma_mh);
    printf("Ten: %s\n", mh.ten_mh);
    printf("Don vi: %s\n", mh.don_vi);
    printf("Don gia: %d\n", mh.don_gia);
    printf("So luong: %d\n", mh.so_luong);
    writeLog("Sua mat hang - Thong tin hien tai", "Ten: %s, Don vi: %s, Don gia: %d, So luong: %d",
             mh.ten_mh, mh.don_vi, mh.don_gia, mh.so_luong);

    printf("\nNhap thong tin moi (de trong neu khong thay doi):\n");
    
    nhapChuoiTuyChon("Ten mat hang: ", mh.ten_mh, MAX_TEN_MH);
    while(1) {
    	nhapChuoiCoGioiHan("Nhap don vi: ", mh.don_vi, MAX_DON_VI);
    	if(containsDigit(mh.don_vi)) {
    		printf("Loi: Vui long nhap lai dung dinh dang.\n");
    		continue;
		}
		break;
	}
    
    nhapSoTuyChon("Don gia: ", &mh.don_gia, 0);
    nhapSoTuyChon("So luong: ", &mh.so_luong, 0);
    
    writeLog("Sua mat hang - Thong tin cap nhat", "Ten: %s, Don vi: %s, Don gia: %d, So luong: %d",
             mh.ten_mh, mh.don_vi, mh.don_gia, mh.so_luong);

    fseek(fb, pos, SEEK_SET);
    if (fwrite(&mh, sizeof(MatHang), 1, fb) != 1) {
        printf("Loi khi ghi mat hang vao file.\n");
        writeLog("Sua mat hang - Loi", "Ghi mat hang vao file that bai.");
        return -1;
    } 
    fclose(fb);
    *outMH = mh;
    
    printf("Da cap nhat thong tin mat hang.\n");
    printf("Nhan phim bat ky de tiep tuc...");
	getch();
    writeLog("Sua mat hang", "Cap nhat thanh cong: %s", mh.ma_mh);
    
    return 1;
}

// Hàm xoa mat hang 
int xoaMatHang(MatHang *outMH) {
    MatHang mh;
    int found = 0;
    
    printf("\nXOA MAT HANG\n");
    while (1) {
        nhapChuoiCoGioiHan("Nhap ma mat hang can xoa (Dinh dang: MHxxxxx): ", mh.ma_mh, MAX_MA_MH);
        writeLog("Xoa mat hang - Nhap ma mat hang", "%s", mh.ma_mh);

        if (!kiemTraDinhDangMaMH(mh.ma_mh)) {
            printf("Loi: Ma mat hang khong dung dinh dang. Vui long nhap lai (VD: MH12345).\n");
            writeLog("Xoa mat hang - Loi", "Ma mat hang khong dung dinh dang: %s", mh.ma_mh);
            continue;
        }
        break;
    }

    FILE *fb = fopen(FILE_MH, "rb");
	if (fb == NULL) {
    	printf("Khong the mo file MH.BIN\n");
    	writeLog("Xoa mat hang - Loi", "Khong mo duoc file MH.BIN de ghi.");
    	return -1;
	}

	FILE *tempFile = fopen("TEMP.BIN", "wb");
	if (tempFile == NULL) {
    	printf("Khong the tao file tam\n");
    	writeLog("Xoa mat hang - Loi", "Khong tao duoc file tam TEMP.BIN");
    	fclose(fb);
    	return -1;
	}

        MatHang temp;
        while (fread(&temp, sizeof(MatHang), 1, fb)) {
            if (strcmp(temp.ma_mh, mh.ma_mh) == 0) {
                found = 1;
                mh = temp;
                writeLog("Xoa mat hang - Tim thay mat hang can xoa", "Thong tin hien tai: Ten: %s, Don vi: %s, Don gia: %d, So luong: %d",
                     mh.ten_mh, mh.don_vi, mh.don_gia, mh.so_luong);
            } else {
            	fwrite(&temp, sizeof(MatHang), 1, tempFile);
        	}
        }

    fclose(fb);
    fclose(tempFile);

    if (!found) {
        printf("Khong tim thay mat hang co ma so %s\n", mh.ma_mh);
        writeLog("Xoa mat hang - Loi", "Khong tim thay ma mat hang: %s", mh.ma_mh);
        remove("TEMP.BIN");
        return -1;
    } else {
        remove(FILE_MH);
        rename("TEMP.BIN", FILE_MH);
        printf("Da xoa mat hang co ma so %s\n", mh.ma_mh);
        printf("Nhan phim bat ky de tiep tuc...");
		getch();
    	writeLog("Xoa mat hang", "Xoa thanh cong mat hang: %s", mh.ma_mh);
        *outMH = mh;
    	return 1;
    }
}

// Ham hien thi danh sach mat hang
int hienThiMatHang() {
    printf("\nDANH SACH MAT HANG\n");
    writeLog("Hien thi mat hang", "Bat dau hien thi danh sach mat hang.");
    
    FILE *fb = fopen(FILE_MH, "rb");
    if (fb == NULL) {
        printf("Khong the mo file MH.BIN\n");
        writeLog("Hien thi mat hang", "Khong mo duoc file MH.BIN.");
        return -1;
    }

    MatHang mh;
    printf("%-10s %-20s %-10s %-20s %-20s\n", 
           "Ma so", "Ten", "Don vi", "Don gia", "So luong");
    printf("--------------------------------------------------------------------------\n");
    
    writeLog("Hien thi mat hang", "%-10s %-20s %-10s %-20s %-20s",
             "Ma so", "Ten", "Don vi", "Don gia", "So luong");

    while (fread(&mh, sizeof(MatHang), 1, fb)) {
        printf("%-10s %-20s %-10s %-20d %-20d\n", 
               mh.ma_mh, mh.ten_mh, mh.don_vi, mh.don_gia, mh.so_luong);
               
        writeLog("Hien thi mat hang", "%-10s %-20s %-10s %-20d %-20d", 
                 mh.ma_mh, mh.ten_mh, mh.don_vi, mh.don_gia, mh.so_luong);
    }

    fclose(fb);
    writeLog("Hien thi mat hang", "Ket thuc hien thi danh sach mat hang.");
    return 1;
}

int timKiemMatHang(MatHang *outMH) {
    MatHang mh;
    MatHang temp;
    int found = 0;
    
    printf("\nTIM KIEM MAT HANG\n");
    writeLog("Tim kiem mat hang - Bat dau", NULL);

    while (1) {
        nhapChuoiCoGioiHan("Nhap ma mat hang (Dinh dang: MHxxxxx): ", mh.ma_mh, MAX_MA_MH);
        writeLog("Tim kiem mat hang - Nhap ma mat hang", "%s", mh.ma_mh);

        if (!kiemTraDinhDangMaMH(mh.ma_mh)) {
            printf("Loi: Ma mat hang khong dung dinh dang. Vui long nhap lai (VD: MH12345).\n");
            writeLog("Loi dinh dang", "Ma sai dinh dang: %s", mh.ma_mh);
            continue;
        }
        break;
    }

    FILE *file = fopen(FILE_MH, "rb");
    if (file == NULL) {
        printf("Khong the mo file MH.BIN\n");
        writeLog("Loi mo file", "Khong the mo file: %s", FILE_MH);
        return -1;
    }
    writeLog("Mo file thanh cong", "Dang tim kiem ma mat hang: %s", mh.ma_mh);

    while (fread(&temp, sizeof(MatHang), 1, file)) {
        if (strcmp(mh.ma_mh, temp.ma_mh) == 0) {
            found = 1;
            mh = temp;
            printf("\nTHONG TIN MAT HANG\n");
            printf("Ma so: %s\n", mh.ma_mh);
            printf("Ten: %s\n", mh.ten_mh);
            printf("Don vi: %s\n", mh.don_vi);
            printf("Don gia: %d\n", mh.don_gia);
            printf("So luong: %d\n", mh.so_luong);
            writeLog("Tim thay mat hang", "Ma: %s, Ten: %s, Don gia: %d, So luong: %d",
                     mh.ma_mh, mh.ten_mh, mh.don_gia, mh.so_luong);
            break;
        }
    }

    fclose(file);

    if (found) {
        *outMH = mh;
        writeLog("Ket qua tim kiem", "Tim thay mat hang: %s", mh.ma_mh);
        return 1;
    } else {
    	printf("Khong the tim thay mat hang: %s\n", mh.ma_mh);
    	writeLog("Ket qua tim kiem", "Khong tim thay mat hang: %s", mh.ma_mh);
        return 0;
    }
}


