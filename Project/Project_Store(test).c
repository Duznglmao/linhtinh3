#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_PRODUCTS 100
#define MAX_TRANSACTIONS 1000

typedef struct {
    char productId[10];
    char name[50];
    char unit[10];
    int qty;
    int price;
    int status; // 1 = Con su dung, 0 = Da khoa
} Product;

typedef struct {
    char productId[10];
    int quantity;
    char type; // 'I' = Nhap kho, 'O' = Xuat kho
    time_t timestamp;
} Transaction;

Product products[MAX_PRODUCTS];
int productCount = 0;

Transaction transactions[MAX_TRANSACTIONS];
int transactionCount = 0;

// ===================== HAM HO TRO =====================
int findProductIndex(const char *id) {
    for (int i = 0; i < productCount; i++) {
        if (strcmp(products[i].productId, id) == 0) {
            return i;
        }
    }
    return -1;
}

int safeInput(const char *prompt, int allowZero) {
    char line[100];
    int x;
    while (1) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin) || line[0] == '\n') {
            printf("Khong duoc de trong!\n");
            continue;
        }
        if (sscanf(line, "%d", &x) != 1 || x < 0 || (!allowZero && x == 0)) {
            printf("Gia tri khong hop le! Vui long nhap lai.\n");
            continue;
        }
        return x;
    }
}

int safeInputAllowEmpty(const char *prompt, int *value) {
    char line[100];
    while (1) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin)) continue;

        line[strcspn(line, "\n")] = 0;

        if (strlen(line) == 0) return 0; // Enter -> khong thay doi

        int x;
        if (sscanf(line, "%d", &x) != 1 || x < 0) {
            printf("Gia tri khong hop le! Vui long nhap lai.\n");
            continue;
        }
        *value = x;
        return 1;
    }
}

void inputString(const char *prompt, char *dest, int maxLen, int allowEmpty) {
    char line[256];
    while (1) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin)) continue;

        line[strcspn(line, "\n")] = 0;

        // Loai bo khoang trang dau/cuoi
        char *start = line;
        while (*start && isspace((unsigned char)*start)) start++;
        char *end = start + strlen(start) - 1;
        while (end >= start && isspace((unsigned char)*end)) end--;
        *(end + 1) = '\0';

        if (!allowEmpty && strlen(start) == 0) {
            printf("Khong duoc de trong! Vui long nhap lai.\n");
            continue;
        }

        strncpy(dest, start, maxLen - 1);
        dest[maxLen - 1] = '\0';
        break;
    }
}

// ===================== THEM SAN PHAM =====================
void addProductManual() {
    if (productCount >= MAX_PRODUCTS) {
        printf("\n>>> Danh sach san pham da day! Khong the them moi.\n\n");
        return;
    }

    Product p;
    p.status = 1;

    inputString("Nhap ma hang: ", p.productId, sizeof(p.productId), 0);
    if (findProductIndex(p.productId) != -1) {
        printf("\n>>> Ma hang da ton tai! Vui long chon ma khac.\n\n");
        return;
    }

    inputString("Nhap ten hang hoa: ", p.name, sizeof(p.name), 0);
    inputString("Nhap don vi tinh: ", p.unit, sizeof(p.unit), 0);
    p.qty = safeInput("Nhap so luong ton kho: ", 1);
    p.price = safeInput("Nhap gia tien: ", 0);

    products[productCount] = p;
    productCount++;
    printf("\n>>> Them moi hang hoa thanh cong!\n\n");
}

void addProductAuto() {
    if (productCount + 10 > MAX_PRODUCTS) {
        printf("\n>>> Khong du cho de them 10 san pham! (Con %d vi tri)\n\n", MAX_PRODUCTS - productCount);
        return;
    }

    char baseName[50], unit[10];
    inputString("Nhap ten co ban (VD: Dep Lao): ", baseName, sizeof(baseName), 0);
    inputString("Nhap don vi tinh: ", unit, sizeof(unit), 0);
    int basePrice = safeInput("Nhap gia khoi diem: ", 0);
    int priceStep = safeInput("Buoc tang gia: ", 0);

    printf("\n=== DANG THEM 10 SAN PHAM TU DONG ===\n");
    for (int i = 1; i <= 10; i++) {
        Product p;
        p.status = 1;
        sprintf(p.productId, "AUTO%d", productCount + i);
        sprintf(p.name, "%s %d", baseName, i);
        strcpy(p.unit, unit);
        p.qty = 10 + (rand() % 41);
        p.price = basePrice + (i - 1) * priceStep;

        products[productCount] = p;
        productCount++;

        printf("%2d. %s | %-20s | %-6s | SL: %3d | Gia: %8d\n",
               i, p.productId, p.name, p.unit, p.qty, p.price);
    }
    printf("=== HOAN TAT THEM 10 SAN PHAM ===\n\n");
}

void addProduct() {
    printf("\n   === THEM SAN PHAM ===\n");
    printf("   1. Them thu cong\n");
    printf("   2. Them tu dong 10 san pham\n");
    printf("   0. Quay lai\n");
    printf("   ----------------------\n");
    int choice = safeInput("   Chon: ", 1);

    if (choice == 1) addProductManual();
    else if (choice == 2) addProductAuto();
    else if (choice != 0) printf("\n>>> Lua chon khong hop le!\n\n");
}

// ===================== CAP NHAT & QUAN LY =====================
void updateProduct() {
    char id[10];
    inputString("Nhap ma hang can cap nhat: ", id, sizeof(id), 0);

    int idx = findProductIndex(id);
    if (idx == -1) {
        printf("\n>>> Vat tu <%s> khong ton tai.\n\n", id);
        return;
    }

    printf("\nChinh sua thong tin: %s\n", products[idx].name);
    printf("De trong (Enter) neu khong muon thay doi.\n\n");

    char temp[100];
    inputString("Ten moi: ", temp, sizeof(temp), 1);
    if (strlen(temp) > 0) strcpy(products[idx].name, temp);

    inputString("Don vi tinh moi: ", temp, sizeof(temp), 1);
    if (strlen(temp) > 0) strcpy(products[idx].unit, temp);

    int val;
    printf("So luong moi (-Enter neu giu nguyen): ");
    if (safeInputAllowEmpty("", &val)) products[idx].qty = val;

    printf("Gia moi (-Enter neu giu nguyen): ");
    if (safeInputAllowEmpty("", &val)) products[idx].price = val;

    printf("\n>>> Cap nhat thong tin thanh cong!\n\n");
}

void manageStatus() {
    char id[10];
    inputString("Nhap ma vat tu can khoa/mo: ", id, sizeof(id), 0);

    int idx = findProductIndex(id);
    if (idx == -1) {
        printf("\n>>> Vat tu <%s> khong ton tai.\n\n", id);
        return;
    }

    if (products[idx].status == 1) {
        products[idx].status = 0;
        printf("\n>>> Da KHOA san pham: %s\n\n", products[idx].name);
    } else {
        products[idx].status = 1;
        printf("\n>>> Da MO KHOA san pham: %s\n\n", products[idx].name);
    }
}

// ===================== TIM KIEM =====================
void searchProduct() {
    char keyword[50];
    inputString("\nNhap ma hoac ten can tim: ", keyword, sizeof(keyword), 0);

    printf("\n");
    printf("══════════════════════════════════════════════════════════════════════════\n");
    printf("                             KET QUA TIM KIEM                             \n");
    printf("══════════════════════════════════════════════════════════════════════════\n");

    int found = 0;
    char keyLower[50];
    for (int i = 0; keyword[i]; i++) keyLower[i] = tolower((unsigned char)keyword[i]);
    keyLower[strlen(keyword)] = '\0';

    for (int i = 0; i < productCount; i++) {
        if (products[i].status == 0) continue;

        char nameLower[50];
        for (int j = 0; products[i].name[j]; j++) nameLower[j] = tolower((unsigned char)products[i].name[j]);
        nameLower[strlen(products[i].name)] = '\0';

        int matchId = (strcmp(products[i].productId, keyword) == 0);
        int matchName = (strstr(nameLower, keyLower) != NULL);

        if (matchId || matchName) {
            found++;
            printf("%2d. %-10s | %-25s | %-8s | SL: %4d | Gia: %8d | %s\n",
                   found, products[i].productId, products[i].name,
                   products[i].unit, products[i].qty, products[i].price,
                   products[i].status ? "Con su dung" : "Da khoa");
        }
    }

    if (found == 0) printf("          Khong tim thay san pham nao phu hop!\n");
    else printf("          Tim thay %d san pham.\n", found);

    printf("══════════════════════════════════════════════════════════════════════════\n\n");
}

// ===================== PHAN TRANG =====================
// ... (bản phân trang, sắp xếp, giao dịch, lịch sử tương tự, chỉ thay toán tử 3 ngôi bằng if-else)
// ===================== PHAN TRANG =====================
void displayProductsPaginated() {
    if (productCount == 0) {
        printf("\n>>> Danh sach san pham trong!\n\n");
        return;
    }

    const int itemsPerPage = 10;
    int totalPages = (productCount + itemsPerPage - 1) / itemsPerPage;
    int page = 1;

    while (1) {
        printf("══════════════════════════════════════════════════════════════════════════════════\n");
        printf("                               DANH SACH HANG HOA                               \n");
        printf("══════════════════════════════════════════════════════════════════════════════════\n");
        printf("STT | Ma hang    | Ten hang               | Don vi  | So luong | Gia        | Trang thai\n");
        printf("----+------------+------------------------+---------+----------+------------+------------\n");

        int start = (page - 1) * itemsPerPage;
        int end = start + itemsPerPage;
        if (end > productCount) end = productCount;

        for (int i = start; i < end; i++) {
            char *status;
            if (products[i].status == 1) status = "Con su dung";
            else status = "Da khoa";

            printf("%3d | %-10s | %-22s | %-7s | %8d | %10d | %s\n",
                   i + 1, products[i].productId, products[i].name,
                   products[i].unit, products[i].qty, products[i].price, status);
        }

        printf("----+------------+------------------------+---------+----------+------------+------------\n");
        printf("                              Trang %d/%d    |    Tong: %d san pham\n", page, totalPages, productCount);
        printf("\n");
        printf("   [p] Trang truoc    [n] Trang sau    [so] Nhay trang    [q] Thoat\n");
        printf("   Chon: ");

        char input[50];
        if (!fgets(input, sizeof(input), stdin)) continue;
        input[strcspn(input, "\n")] = 0;

        if (strlen(input) == 0) continue;

        char cmd = tolower((unsigned char)input[0]);
        if (cmd == 'q') {
            printf("\nThoat xem danh sach.\n\n");
            break;
        } else if (cmd == 'n') {
            if (page < totalPages) page++;
            else printf("\nDa o trang cuoi!\n");
        } else if (cmd == 'p') {
            if (page > 1) page--;
            else printf("\nDa o trang dau!\n");
        } else {
            int newPage;
            if (sscanf(input, "%d", &newPage) == 1 && newPage >= 1 && newPage <= totalPages) {
                page = newPage;
            } else {
                printf("\nTrang khong hop le!\n");
            }
        }
    }
}

// ===================== SAP XEP =====================
void sortProducts() {
    if (productCount == 0) {
        printf("\n>>> Danh sach rong, khong the sap xep!\n\n");
        return;
    }

    printf("\n   === SAP XEP SAN PHAM ===\n");
    printf("   1. Theo ten (A -> Z)\n");
    printf("   2. Theo so luong (tang dan)\n");
    printf("   3. Theo gia (tang dan)\n");
    int choice = safeInput("   Chon tieu chi: ", 0);

    // Bubble sort
    for (int i = 0; i < productCount - 1; i++) {
        for (int j = 0; j < productCount - i - 1; j++) {
            int shouldSwap = 0;

            if (choice == 1) {
                char n1[50], n2[50];
                strcpy(n1, products[j].name);
                strcpy(n2, products[j+1].name);
                for (int k = 0; n1[k]; k++) n1[k] = tolower((unsigned char)n1[k]);
                for (int k = 0; n2[k]; k++) n2[k] = tolower((unsigned char)n2[k]);
                if (strcmp(n1, n2) > 0) shouldSwap = 1;
            } else if (choice == 2) {
                if (products[j].qty > products[j+1].qty) shouldSwap = 1;
            } else if (choice == 3) {
                if (products[j].price > products[j+1].price) shouldSwap = 1;
            }

            if (shouldSwap) {
                Product temp = products[j];
                products[j] = products[j+1];
                products[j+1] = temp;
            }
        }
    }

    if (choice >= 1 && choice <= 3) {
        printf("\n>>> Sap xep thanh cong!\n\n");
        displayProductsPaginated();
    } else {
        printf("\n>>> Lua chon khong hop le!\n\n");
    }
}

// ===================== GIAO DICH =====================
void transactionInOut() {
    char id[10];
    inputString("\nNhap ma vat tu: ", id, sizeof(id), 0);

    int idx = findProductIndex(id);
    if (idx == -1) {
        printf("\n>>> Vat tu <%s> khong ton tai!\n\n", id);
        return;
    }
    if (products[idx].status == 0) {
        printf("\n>>> Vat tu nay dang bi KHOA! Khong the giao dich.\n\n");
        return;
    }

    printf("   1. Nhap kho\n");
    printf("   2. Xuat kho\n");
    int type = safeInput("   Chon loai giao dich: ", 0);
    if (type != 1 && type != 2) {
        printf("\n>>> Loai giao dich khong hop le!\n\n");
        return;
    }

    int qty = safeInput("   Nhap so luong: ", 0);
    if (type == 2 && qty > products[idx].qty) {
        printf("\n>>> Khong du hang trong kho! (Ton: %d)\n\n", products[idx].qty);
        return;
    }

    // Luu giao dich
    if (transactionCount < MAX_TRANSACTIONS) {
        strcpy(transactions[transactionCount].productId, id);
        transactions[transactionCount].quantity = qty;

        if (type == 1)
            transactions[transactionCount].type = 'I';
        else
            transactions[transactionCount].type = 'O';

        transactions[transactionCount].timestamp = time(NULL);
        transactionCount++;
    }

    if (type == 1) {
        products[idx].qty += qty;
        printf("\n>>> Nhap kho thanh cong! Ton moi: %d\n\n", products[idx].qty);
    } else {
        products[idx].qty -= qty;
        printf("\n>>> Xuat kho thanh cong! Ton con: %d\n\n", products[idx].qty);
    }
}

void transactionHistory() {
    char id[10];
    inputString("\nNhap ma hang can xem lich su: ", id, sizeof(id), 0);

    printf("\n");
    printf("══════════════════════════════════════════════════════════════════════════\n");
    printf("                       LICH SU GIAO DICH - %s                      \n", id);
    printf("══════════════════════════════════════════════════════════════════════════\n");
    printf("STT | Thoi gian           | Loai       | So luong\n");
    printf("----+--------------------+------------+----------\n");

    int found = 0;
    for (int i = 0; i < transactionCount; i++) {
        if (strcmp(transactions[i].productId, id) == 0) {
            found++;
            char timeStr[30];
            struct tm *tm = localtime(&transactions[i].timestamp);
            strftime(timeStr, sizeof(timeStr), "%d/%m/%Y %H:%M", tm);

            char *loai;
            if (transactions[i].type == 'I') loai = "Nhap kho";
            else loai = "Xuat kho";

            printf("%3d | %-18s | %-10s | %8d\n", found, timeStr, loai, transactions[i].quantity);
        }
    }

    if (found == 0) printf("          Chua co giao dich nao cho san pham nay.\n");
    else {
        printf("----+--------------------+------------+----------\n");
        printf("          Tong cong: %d giao dich\n", found);
    }
    printf("══════════════════════════════════════════════════════════════════════════\n\n");
}

// ===================== MENU =====================
void mainMenu() {
    printf("\n");
    printf("╔════════════════════════════════════════╗\n");
    printf("║        QUAN LY CUA HANG VAT TU         ║\n");
    printf("╠════════════════════════════════════════╣\n");
    printf("║  1. Quan ly san pham                   ║\n");
    printf("║  2. Quan ly giao dich                  ║\n");
    printf("║  0. Thoat chuong trinh                 ║\n");
    printf("╚════════════════════════════════════════╝\n");
}

void firstMenu() {
    printf("\n");
    printf("╔════════════════════════════════════════╗\n");
    printf("║          QUAN LY SAN PHAM              ║\n");
    printf("╠════════════════════════════════════════╣\n");
    printf("║  1. Them san pham                      ║\n");
    printf("║  2. Cap nhat thong tin                 ║\n");
    printf("║  3. Khoa / Mo khoa san pham            ║\n");
    printf("║  4. Tim kiem                           ║\n");
    printf("║  5. Xem danh sach (phan trang)         ║\n");
    printf("║  6. Sap xep                            ║\n");
    printf("║  0. Quay lai                           ║\n");
    printf("╚════════════════════════════════════════╝\n");
}

void secondMenu() {
    printf("\n");
    printf("╔════════════════════════════════════════╗\n");
    printf("║          QUAN LY GIAO DICH             ║\n");
    printf("╠════════════════════════════════════════╣\n");
    printf("║  1. Nhap kho / Xuat kho                ║\n");
    printf("║  2. Xem lich su giao dich              ║\n");
    printf("║  0. Quay lai                           ║\n");
    printf("╚════════════════════════════════════════╝\n");
}

// ===================== MAIN =====================
int main() {
    srand(time(NULL));
    int choice;

    do {
        mainMenu();
        choice = safeInput("Chon chuc nang: ", 1);

        if (choice == 1) {
            int sub;
            do {
                firstMenu();
                sub = safeInput("Chon chuc nang: ", 1);

                if (sub == 1) addProduct();
                else if (sub == 2) updateProduct();
                else if (sub == 3) manageStatus();
                else if (sub == 4) searchProduct();
                else if (sub == 5) displayProductsPaginated();
                else if (sub == 6) sortProducts();
                else if (sub != 0) printf("\n>>> Lua chon khong hop le!\n\n");

            } while (sub != 0);
        } 
        else if (choice == 2) {
            int sub;
            do {
                secondMenu();
                sub = safeInput("Chon chuc nang: ", 1);

                if (sub == 1) transactionInOut();
                else if (sub == 2) transactionHistory();
                else if (sub != 0) printf("\n>>> Lua chon khong hop le!\n\n");

            } while (sub != 0);
        } 
        else if (choice == 0) {
            printf("\nCam on ban da su dung chuong trinh!\n");
            printf("Chuc mot ngay tot lanh!\n\n");
        } 
        else {
            printf("\n>>> Lua chon khong hop le!\n\n");
        }

    } while (choice != 0);

    return 0;
}
