#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

// ========================= STRUCT ============================
typedef struct {
    char accountId[20];
    char fullName[50];
    char phone[15];
    double balance;
    int status;
} Account;

Account accounts[MAX] = {
    {"ACC001", "Nguyen Van A", "0901234567", 1500000.0, 1},
    {"ACC002", "Tran Thi B", "0912345678", 2500000.0, 1},
    {"ACC003", "Le Van C", "0987654321", 500000.0, 0},
    {"ACC004", "Pham Thi D", "0931122334", 10000000.0, 1},
    {"ACC005", "Hoang Van E", "0977788999", 750000.0, 1},	
    {"ACC006", "Vo Thi F", "0834567890", 3200000.0, 0},
    {"ACC007", "Do Van G", "0856677889", 900000.0, 1},
    {"ACC008", "Bui Thi H", "0825566778", 12500000.0, 1},
    {"ACC009", "Phan Van I", "0966688899", 2000000.0, 0},
    {"ACC010", "Dang Thi K", "0945566778", 4500000.0, 1}
};
int accCount = 10;


// ======================= HÀM TI?N ÍCH ==========================

// Xóa ký t? '\n'
void trimNewline(char *s) {
    s[strcspn(s, "\n")] = '\0';
}

// Hàm tìm id
int findAccountIndex(char id[]) {
    for (int i = 0; i < accCount; i++) {
        if (strcmp(accounts[i].accountId, id) == 0)
            return i;
    }
    return -1;
}

// HÀM B? SUNG: tìm chu?i không phân bi?t hoa/thu?ng
int containsIgnoreCase(const char *str, const char *keyword) {
    char s1[100], s2[100];
    strcpy(s1, str);
    strcpy(s2, keyword);

    // dua v? lowercase
    for (int i = 0; s1[i]; i++) s1[i] = tolower(s1[i]);
    for (int i = 0; s2[i]; i++) s2[i] = tolower(s2[i]);

    return strstr(s1, s2) != NULL;
}

// ========================= CH?C NANG ================================


void addAccount() {
    int isDuplicate;
    if (accCount >= MAX) {
        printf("Danh sach tai khoan da day!\n");
        return;
    }

    Account acc;

    // nh?p ID
    do {
        printf("Nhap Account ID: ");
        fgets(acc.accountId, sizeof(acc.accountId), stdin);
        trimNewline(acc.accountId);

        if (strlen(acc.accountId) == 0) {
            printf("Account ID khong duoc de trong!\n");
            continue;
        }

        isDuplicate = (findAccountIndex(acc.accountId) != -1);
        if (isDuplicate)
            printf("ID da ton tai !!!\n");

    } while (isDuplicate || strlen(acc.accountId) == 0);

    // nh?p tên
    do {
        printf("Nhap Full Name: ");
        fgets(acc.fullName, sizeof(acc.fullName), stdin);
        trimNewline(acc.fullName);

        if (strlen(acc.fullName) == 0)
            printf("Full Name khong duoc de trong!\n");

    } while (strlen(acc.fullName) == 0);

    // nh?p phone
    do {
        printf("Nhap Phone: ");
        fgets(acc.phone, sizeof(acc.phone), stdin);
        trimNewline(acc.phone);

        if (strlen(acc.phone) != 10) {
            printf("Phone phai co dung 10 so!\n");
            continue;
        }

        int isDigit = 1;
        for (int i = 0; i < 10; i++) {
            if (!isdigit(acc.phone[i])) {
                isDigit = 0; break;
            }
        }
        if (!isDigit) {
            printf("Phone chi duoc chua so!\n");
            continue;
        }

        // ki?m tra trùng
        isDuplicate = 0;
        for (int i = 0; i < accCount; i++) {
            if (strcmp(accounts[i].phone, acc.phone) == 0) {
                isDuplicate = 1;
                printf("Phone da ton tai!\n");
                break;
            }
        }

    } while (strlen(acc.phone) != 10 || isDuplicate);

    acc.balance = 0;
    acc.status = 1;

    accounts[accCount++] = acc;
    printf("Them tai khoan thanh cong!\n");
}

void updateAccount() {
    char id[20];
    int index;

    do {
        printf("Nhap Account ID muon cap nhat: ");
        fgets(id, sizeof(id), stdin);
        trimNewline(id);

        index = findAccountIndex(id);
        if (index == -1)
            printf("Khong tim thay tai khoan!\n");

    } while (index == -1);

    // update name
    char tempName[50];
    printf("Nhap Full Name moi: ");
    fgets(tempName, sizeof(tempName), stdin);
    trimNewline(tempName);

    if (strlen(tempName) != 0)
        strcpy(accounts[index].fullName, tempName);

    // update phone
    int isDuplicate;
    do {
        printf("Nhap Phone moi: ");
        fgets(accounts[index].phone, sizeof(accounts[index].phone), stdin);
        trimNewline(accounts[index].phone);

        if (strlen(accounts[index].phone) != 10) {
            printf("Phone phai 10 so! Vui long nhap lai\n");
            continue;
        }

        isDuplicate = 0;
        for (int i = 0; i < accCount; i++) {
            if (i == index) continue;
            if (strcmp(accounts[i].phone, accounts[index].phone) == 0) {
                isDuplicate = 1;
                break;
            }
        }
        if(isDuplicate==1){
        	printf("SDT da ton tai!!\n");
        	continue;
		}

    } while (isDuplicate||strlen(accounts[index].phone)!=10);

    printf("Cap nhat thanh cong!\n");
}

void lockAccount() {
    char id[20];
    int index;

    do {
        printf("Nhap id tai khoan can khoa: ");
        fgets(id, sizeof(id), stdin);
        trimNewline(id);

        index = findAccountIndex(id);
        if (index == -1)
            printf("Khong tim thay tai khoan!\n");

    } while (index == -1);

    printf("\n--- Thong tin tai khoan ---\n");
    printf("ID: %s\n", accounts[index].accountId);
    printf("Ten: %s\n", accounts[index].fullName);
    printf("SDT: %s\n", accounts[index].phone);
    printf("So du: %.2lf\n", accounts[index].balance);
    printf("Trang thai: %s\n", accounts[index].status == 1 ? "Active" : "Locked");
	
	if(accounts[index].status==0){
		printf("Tai khoan da bi khoa");
		return;
	}
    char confirm;
    printf("Ban co chac muon khoa (Y/N): ");
    scanf("%c", &confirm);
    getchar();

    if (confirm == 'Y' || confirm == 'y') {
        accounts[index].status = 0;
        printf("Khoa tai khoan thanh cong!\n");
    } else {
        printf("Da huy thao tac.\n");
    }
}

void searchAccount() {
    int choice;
    printf("\n===== TIM KIEM TAI KHOAN =====\n");
    printf("1. Tim theo ID\n");
    printf("2. Tim theo ten\n");
    printf("Chon: ");
    scanf("%d", &choice);
    getchar();

    if (choice == 1) {
        char id[20];
        int found;

        do {
            printf("Nhap Account ID: ");
            fgets(id, sizeof(id), stdin);
            trimNewline(id);

            found = 0;
            for (int i = 0; i < accCount; i++) {
                if (containsIgnoreCase(accounts[i].accountId, id)) {
                    found = 1;
                    printf("ID: %s\n", accounts[i].accountId);
                    printf("Full Name: %s\n", accounts[i].fullName);
                    printf("Phone: %s\n", accounts[i].phone);
                    printf("Balance: %.2lf\n", accounts[i].balance);
                    printf("Status: %d\n", accounts[i].status);
                }
            }

            if (!found)
                printf("Khong tim thay ID, nhap lai!\n");

        } while (!found);

    } else if (choice == 2) {
        char name[50];

        do {
            printf("Nhap ten can tim: ");
            fgets(name, sizeof(name), stdin);
            trimNewline(name);

            if (strlen(name) == 0)
                printf("Ten khong duoc rong!\n");

        } while (strlen(name) == 0);

        printf("\n=== Ket qua tim kiem ===\n");
        int found = 0;

        for (int i = 0; i < accCount; i++) {
            if (containsIgnoreCase(accounts[i].fullName, name)) {
                found = 1;
                printf("ID: %s\n", accounts[i].accountId);
                printf("Full Name: %s\n", accounts[i].fullName);
                printf("Phone: %s\n", accounts[i].phone);
                printf("Balance: %.2lf\n", accounts[i].balance);
                printf("Status: %d\n\n", accounts[i].status);
            }
        }

        if (!found)
            printf("Khong tim thay!\n");

    } else {
        printf("Lua chon khong hop le!\n");
    }
}

void listAccountsByPage() {
    int page_number, page_size = 10;

    printf("Nhap so trang muon xem: ");
    scanf("%d", &page_number);
    getchar();

    if (page_number <= 0) {
        printf("So trang khong hop le!\n");
        return;
    }

    int total_pages = (accCount + page_size - 1) / page_size;

    if (page_number > total_pages) {
        printf("Khong co trang nay!\n");
        return;
    }

    int start = (page_number - 1) * page_size;
    int end = start + page_size;
    if (end > accCount) end = accCount;

    printf("\n===== DANH SACH - TRANG %d/%d =====\n", page_number, total_pages);
    for (int i = start; i < end; i++) {
        printf("%s - %s - %s - %.2lf - %s\n",
               accounts[i].accountId,
               accounts[i].fullName,
               accounts[i].phone,
               accounts[i].balance,
               accounts[i].status == 1 ? "Active" : "Locked");
    }
}

void sortAccounts() {
    if (accCount == 0) {
        printf("Khong co du lieu!\n");
        return;
    }

    int choice;
    printf("1. Theo so du (giam dan)\n");
    printf("2. Theo ten (A-Z)\n");
    printf("Chon: ");
    scanf("%d", &choice);
    getchar();

    for (int i = 0; i < accCount - 1; i++) {
        int best = i;

        for (int j = i + 1; j < accCount; j++) {
            if (choice == 1) {
                // Sap xep theo so du giam dan
                if (accounts[j].balance > accounts[best].balance) {
                    best = j;
                }
            } else {
                // Sap xep theo tên A-Z
                if (strcmp(accounts[j].fullName, accounts[best].fullName) < 0) {
                    best = j;
                }
            }
        }

          
        if (best != i) {
            Account temp = accounts[i];
            accounts[i] = accounts[best];
            accounts[best] = temp;
        }
    }

    printf("Sap xep thanh cong!\n");
}

// ========================= MENU ===================================
void menu() {
    printf("\n----MINI BANKING SYSTEM----\n");
    printf("1. Them tai khoan moi\n");
    printf("2. Cap nhat thong tin\n");
    printf("3. Khoa tai khoan\n");
    printf("4. Tra cuu\n");
    printf("5. Danh sach\n");
    printf("6. Sap xep danh sach\n");
    printf("7. Giao dich chuyen khoan\n");
    printf("8. Lich su giao dich\n");
    printf("9. Thoat\n");
    printf("Moi ban nhap lua chon: ");
}

// ========================= MAIN ===================================
int main() {
    int choice;

    do {
        menu();
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: addAccount(); break;
            case 2: updateAccount(); break;
            case 3: lockAccount(); break;
            case 4: searchAccount(); break;
            case 5: listAccountsByPage(); break;
            case 6: sortAccounts(); break;
            case 7:
            case 8:
            case 9:
                printf("Thoat chuong trinh...\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 9);

    return 0;
}
