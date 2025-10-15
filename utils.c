#include "utils.h"

// Ham kiem tra ngay thang nam
int kiemTraNgayHopLe(const char *ngay) {
    int ng, th, nam;
    int n = 0;
    
    int ret = sscanf(ngay, "%d/%d/%d%n", &ng, &th, &nam, &n);
    
    printf("DEBUG: ngay = '%s', ret = %d, n = %d, ngay[n] = '%c' (%d)\n", ngay, ret, n, ngay[n], ngay[n]);

    if (ret != 3 || ngay[n] != '\0' ) {
        return 0;
    }

    if (nam < 1000 || nam > 9999) return 0;

    if (th < 1 || th > 12) return 0;

    int ngayTrongThang;
    switch (th) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            ngayTrongThang = 31;
            break;
        case 4: case 6: case 9: case 11:
            ngayTrongThang = 30;
            break;
        case 2:
            if ((nam % 400 == 0) || (nam % 100 != 0 && nam % 4 == 0)) {
                ngayTrongThang = 29;
            } else {
                ngayTrongThang = 28;
            }
            break;
    }
    
    return (ng >= 1 && ng <= ngayTrongThang);
}

void nhapChuoiCoGioiHan(const char *prompt, char *buffer, size_t max_len) {
    while (1) {
        printf("%s", prompt);

        if (fgets(buffer, max_len, stdin) == NULL) {
            buffer[0] = '\0';
            return;
        }

        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0'; // Xoa ky tu newline
        } else {
            int c;
            while ((c = getchar()) != '\n' && c != EOF); // Xoa bo ky tu con lai
            printf("Loi: Chuoi qua dai, vui long nhap lai.\n");
            continue;
        }

        if (strlen(buffer) == 0) {
            printf("Loi: Chuoi khong duoc de trong, vui long nhap lai.\n");
            continue;
        }

        break;
    }
}

void nhapChuoiTuyChon(const char *prompt, char *buffer, size_t max_len) {
    char temp[max_len];  

    while (1) {
        printf("%s (Bo qua de giu nguyen): ", prompt);

        if (fgets(temp, max_len, stdin) != NULL) {
            size_t len = strlen(temp);

            if (len > 0 && temp[len - 1] == '\n') {
                temp[len - 1] = '\0'; 
            } else {
                int c;
                while ((c = getchar()) != '\n' && c != EOF); 
                printf("Loi: Chuoi qua dai, vui long nhap lai.\n");
                continue;
            }

            if (strlen(temp) == 0) {
                return;
            }

            strncpy(buffer, temp, max_len - 1);
            buffer[max_len - 1] = '\0'; 

            break;
        }
    }
}


void nhapSoTuyChon(const char *prompt, int *dest, int min_value) {
    char buffer[50];
    printf("%s (Bo qua de giu nguyen): ", prompt);

    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }

        if (strlen(buffer) == 0) return; 

        int value;
        if (sscanf(buffer, "%d", &value) == 1 && value >= min_value) {
            *dest = value;
        } else {
            printf("Loi: Gia tri khong hop le, khong duoc cap nhat.\n");
        }
    }
}

bool containsDigit(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (isdigit((unsigned char)str[i]))
            return true;  
    }
    return false;  
}


// Ham kiem tra chuoi co phai so thuc ko
int kiemTraSoThuc(const char *s) {
    int dot_count = 0;
    if (*s == '-' || *s == '+') s++;

    if (*s == '\0') return 0; 

    while (*s) {
        if (*s == '.') {
            dot_count++;
            if (dot_count > 1) return 0;
        } else if (!isdigit(*s)) {
            return 0;
        }
        s++;
    }
    return 1;
}

// Ham kiem tra dinh dang ma mat hang (MHxxxxx)
int kiemTraDinhDangMaMH(const char *ma_mh) {
    if (strlen(ma_mh) != 7) return 0;
    if (ma_mh[0] != 'M' || ma_mh[1] != 'H') return 0;
    for (int i = 2; i < 7; ++i) {
        if (!isdigit((unsigned char)ma_mh[i])) return 0;
    }
    return 1;
}

// Ham kiem tra dinh dang so nguyen 
int kiemTraDinhDangSoNguyen(const char *prompt, int min_value) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) != 1) {
            while (getchar() != '\n'); // Xoá input rác
            printf("Loi: Vui long nhap so nguyen hop le.\n");
            continue;
        }
        getchar(); // Xoá '\n' sau scanf

        if (value < min_value) {
            printf("Loi: Gia tri phai >= %d.\n", min_value);
            continue;
        }
        return value;
    }
}

// Hàm xoa xuong dong
void xoaXuongDong(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' )) {
        s[len - 1] = '\0';
    }
}

// Hàm xoa % (neu co) cua chiet khau
void loaiBoPhanTram(char *s) {
    size_t len = strlen(s);

    if (len > 0 && s[len - 1] == '%') {
        s[len - 1] = '\0';
    }
}



