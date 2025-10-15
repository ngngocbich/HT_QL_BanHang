#include "define.h"
#include "utils.h"
#include "mat_hang.h"
#include "hoa_don.h"
#include "ctdh.h"
#include "thong_ke.h"


FILE *logFile = NULL;
// Hàm ghi log
void writeLog(const char *action, const char *format, ...) {
    if (logFile == NULL) {
        logFile = fopen("program_log.txt", "a");
        if (logFile == NULL) {
            printf("Khong the mo file log!\n");
            return;
        }
    }

    // Ghi thoi gian
    time_t now;
    time(&now);
    char timeStr[20];
    strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", localtime(&now));

    // Ghi hanh dong chinh
    fprintf(logFile, "[%s] %s\n", timeStr, action);

    // Ghi chi tiet
    if (format != NULL) {
        va_list args;
        va_start(args, format);
        vfprintf(logFile, format, args);
        va_end(args);
        fprintf(logFile, "\n");
    }

    fprintf(logFile, "--------------------------------\n");
    fflush(logFile);
}

// Ham hien thi menu
int showMenu(const char *title, const char *options[], int numOptions) {
	
    int choice = 0;
    int key;
    
    do {
        system("cls"); // Xóa màn hình
        
        printf("Nguyen Ngoc Bich - MSSV: 20237418\n"); 
        
        printf("\n%s\n", title);
        printf("--------------------------------\n");
        
        for (int i = 0; i < numOptions; i++) {
            if (i == choice) {
                printf("> %s\n", options[i]); // D?u > cho l?a ch?n hi?n t?i
            } else {
                printf("  %s\n", options[i]);
            }
        }
        
        printf("\nSu dung phim len/xuong de chon, Enter de xac nhan, ESC de quay lai\n");
        
        key = getch();
		if (key == 27) { // ESC
    		return 0;
		} else if (key == 0 || key == 224) {
    	key = getch();
    	switch (key) {
        	case 72: // Lên
            	if (choice > 0) choice--;
            break;
        	case 80: // Xu?ng
        	    if (choice < numOptions - 1) choice++;
            break;
    	}
		} else if (key == 13) { // Enter
    return choice + 1;
}
    } while (1);
}

int main() {
    // M? file log
    logFile = fopen("program_log.txt", "a");
    if (logFile == NULL) {
        printf("Khong the mo file log! Chuong trinh van chay nhung khong ghi log.\n");
    }
    //writeLog("Bat dau chuong trinh");
    
    // Các menu
    const char *mainMenu[] = {
        "Quan ly mat hang",
        "Quan ly hoa don",
        "Quan ly chi tiet don hang",
        "Tim kiem thong tin",
        "Hien thi hoa don day du",
        "Thong ke doanh thu",
        "Thoat"
    };
    
    const char *matHangMenu[] = {
        "Them mat hang",
        "Sua mat hang",
        "Xoa mat hang",
        "Hien thi danh sach mat hang",
        "Quay lai"
    };
    
    const char *hoaDonMenu[] = {
        "Them hoa don",
        "Sua hoa don",
        "Xoa hoa don",
        "Hien thi danh sach hoa don",
        "Quay lai"
    };
    
    const char *ctdhMenu[] = {
        "Them chi tiet don hang",
        "Sua chi tiet don hang",
        "Xoa chi tiet don hang",
        "Hien thi danh sach chi tiet don hang",
        "Quay lai"
    };
    
    const char *timKiemMenu[] = {
        "Tim kiem mat hang",
        "Tim kiem hoa don",
        "Quay lai"
    };
    
    const char *thongKeMenu[] = {
        "Theo ngay",
        "Theo thang",
        "Theo nam",
        "Quay lai"
    };
    
    int choice;
    
    do {
    	
        choice = showMenu("QUAN LY HOA DON BAN HANG", mainMenu, 7);
        
        switch (choice) {
            case 1: { // Quan ly MH
                int subChoice;
                do {
                    subChoice = showMenu("QUAN LY MAT HANG", matHangMenu, 5);
                    
                    switch (subChoice) {
                    	MatHang mh;
                        case 1: {
							writeLog("Them mat hang", NULL);
                            themMatHang(&mh);
                            break;
						}
						case 2:  {
							writeLog("Sua mat hang", NULL);
                            suaMatHang(&mh); 
                            break;
						}
						case 3: {
							writeLog("Xoa mat hang", NULL);
                            xoaMatHang(&mh); 
                            break;
						}
                        case 4: {
                        	writeLog("Hien thi mat hang", NULL);
                            hienThiMatHang(); 
                            printf("Nhan phim bat ky de tiep tuc...");
                            getch();
                            break;
						}      
                        case 0: break; 
                    
                    }
                } while (subChoice != 0);
                break;
            } 
            case 2: { // Quan ly HD
                int subChoice;
                do {
                    subChoice = showMenu("QUAN LY HOA DON", hoaDonMenu, 5);
                    
                    switch (subChoice) {
                    	HoaDon hd;
                        case 1: 
                            writeLog("Them hoa don", NULL);
                            themHoaDon(&hd); 
                            printf("Nhan phim bat ky de tiep tuc...");
    						getch();
                            break;
                        case 2: 
                            writeLog("Sua hoa don", NULL);
                            suaHoaDon(&hd); 
                            printf("Nhan phim bat ky de tiep tuc...");
                            getch();
                            break;                           
                        case 3: 
                            writeLog("Xoa hoa don", NULL);
                            xoaHoaDon(&hd);
							printf("Nhan phim bat ky de tiep tuc...");
                            getch(); 
                            break;
                        case 4: 
                            writeLog("Hien thi hoa don", NULL);
                            hienThiHoaDon(); 
                            printf("Nhan phim bat ky de tiep tuc...");
                            getch();
                            break;
                        case 0: break;
                    }
                } while (subChoice != 0);
                break;
            }
            case 3: { // Quan ly CTDH
                int subChoice;
                do {
                    subChoice = showMenu("QUAN LY CHI TIET DON HANG", ctdhMenu, 5);
                    
                    switch (subChoice) {
                    	ChiTietDonHang cthd;
                        case 1: {
                        	writeLog("Them chi tiet don hang", NULL);
                            themCTDH(&cthd); 
                            printf("Nhan phim bat ky de tiep tuc...");
                            getch();
                            break;
						}
                        case 2: {
                            writeLog("Sua chi tiet don hang", NULL);
                            suaCTDH(&cthd); 
                            printf("Nhan phim bat ky de tiep tuc...");
                            getch();
                            break;
						}
                    
                        case 3: {
                        	writeLog("Xoa chi tiet don hang", NULL);
                            xoaCTDH(&cthd); 
                            printf("Nhan phim bat ky de tiep tuc...");
                            getch();
                            break;
						}
                        case 4: {
                        	writeLog("Hien thi chi tiet don hang", NULL);
                            hienThiCTDH(cthd); 
                            printf("Nhan phim bat ky de tiep tuc...");
                            getch();
                            break; 
						}
                        case 0: break;
                    }
                } while (subChoice != 0);
                break;
            }
            
            case 4: { // Tim kiem thong tin
                int subChoice;
                do {
                    subChoice = showMenu("TIM KIEM THONG TIN", timKiemMenu, 3);
                    MatHang mh;
                    switch (subChoice) {
                        case 1: {
                        	writeLog("Tim kiem mat hang", NULL);
                            timKiemMatHang(&mh); 
                            printf("Nhan phim bat ky de tiep tuc...");
                            getch();
                            break;
						}
                
                        case 2: {
                        	writeLog("Tim kiem hoa don", NULL);
                            timKiemHoaDon(); 
                            printf("Nhan phim bat ky de tiep tuc...");
                            getch();
                            break;
						}
                        case 0: break;
                    }
                } while (subChoice != 0);
                break;
            }
            
            case 5: { // Hien thi HD day du
                writeLog("Hien thi hoa don day du", NULL);
                hienThiHoaDonDayDu();
                printf("Nhan phim bat ky de tiep tuc...");
                getch();
                break;
            }
            
            case 6: { // Thong ke doanh thu
                int subChoice;
                do {
                    subChoice = showMenu("THONG KE DOANH THU", thongKeMenu, 4);
                    
                    switch (subChoice) {
                        case 1: {
                        	writeLog("Thong ke theo ngay", NULL);
                            thongKeTheoNgay(); 
                            printf("Nhan phim bat ky de tiep tuc...");
                            getch();
                            break;
						}
                        
                        case 2: {
                        	writeLog("Thong ke theo thang", NULL);
                            thongKeTheoThang(); 
                            printf("Nhan phim bat ky de tiep tuc...");
                            getch();
                            break;
						}
                        
                        case 3: {
                        	writeLog("Thong ke theo nam", NULL);
                            thongKeTheoNam(); 
                            printf("Nhan phim bat ky de tiep tuc...");
                            getch();
                            break; 
						}
                        case 0: break;
                    }
                } while (subChoice != 0);
                break;
            } 
            case 7: { // Thoát
                writeLog("Ket thuc chuong trinh", NULL);
                printf("Thoat chuong trinh.\n");
                break;
            } 
        } 
    } while (choice != 7);
    
    // Ðóng file log
    if (logFile != NULL) {
        fclose(logFile);
    }
    
    return 0; 
}
