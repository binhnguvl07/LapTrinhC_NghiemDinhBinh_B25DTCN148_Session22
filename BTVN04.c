#include <stdio.h>
#include <string.h>

typedef struct {
    int day, month, year;
} Date;

typedef struct {
    char orderCode[20];
    char customerName[50];
    Date orderDate;
    double total;
    char status[20];
} Order;

void removeNewline(char str[]) {
    str[strcspn(str, "\n")] = '\0';
}

void inputOrder(Order order[], int *n) {
    while(getchar() != '\n');

    printf("Nhap ma don hang: ");
    fgets(order[*n].orderCode, sizeof(order[*n].orderCode), stdin);
    removeNewline(order[*n].orderCode);

    printf("Nhap ten khach hang: ");
    fgets(order[*n].customerName, sizeof(order[*n].customerName), stdin);
    removeNewline(order[*n].customerName);

    printf("Nhap ngay dat hang (d m y): ");
    scanf("%d %d %d", &order[*n].orderDate.day, &order[*n].orderDate.month, &order[*n].orderDate.year);

    printf("Nhap tong tien: ");
    scanf("%lf", &order[*n].total);

    while(getchar() != '\n');
    printf("Nhap trang thai: ");
    fgets(order[*n].status, sizeof(order[*n].status), stdin);
    removeNewline(order[*n].status);

    (*n)++;
}

void outputOrder(Order order[], int n) {
    if(n == 0) {
        printf("Danh sach don hang rong!\n");
        return;
    }

    printf("\n%-15s %-20s %-12s %-12s %-15s\n",
           "Ma Don", "Khach Hang", "Ngay Dat", "Tong Tien", "Trang Thai");
    printf("-------------------------------------------------------------------------------\n");

    for(int i = 0; i < n; i++) {
        printf("%-15s %-20s %02d/%02d/%04d   %-12.2lf %-15s\n",
               order[i].orderCode,
               order[i].customerName,
               order[i].orderDate.day,
               order[i].orderDate.month,
               order[i].orderDate.year,
               order[i].total,
               order[i].status);
    }
}

void updateOrderStatus(Order order[], int n) {
    char code[20];
    while(getchar() != '\n');

    printf("Nhap ma don hang can cap nhat: ");
    fgets(code, sizeof(code), stdin);
    removeNewline(code);

    for(int i = 0; i < n; i++) {
        if(strcmp(order[i].orderCode, code) == 0) {
            printf("Trang thai moi: ");
            fgets(order[i].status, sizeof(order[i].status), stdin);
            removeNewline(order[i].status);

            printf("Cap nhat thanh cong.\n");
            return;
        }
    }
    printf("Khong tim thay don hang.\n");
}

void deleteOrder(Order order[], int *n) {
    char code[20];
    while(getchar() != '\n');

    printf("Nhap ma don hang can xoa: ");
    fgets(code, sizeof(code), stdin);
    removeNewline(code);

    for(int i = 0; i < *n; i++) {
        if(strcmp(order[i].orderCode, code) == 0) {
            for(int j = i; j < *n - 1; j++) {
                order[j] = order[j + 1];
            }
            (*n)--;
            printf("Xoa thanh cong.\n");
            return;
        }
    }
    printf("Khong tim thay don hang.\n");
}

void sortOrder(Order order[], int n) {
    for(int i = 0; i < n - 1; i++) {
        for(int j = i + 1; j < n; j++) {
            if(order[i].total > order[j].total) {
                Order tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }
    printf("Sap xep thanh cong.\n");
}

void searchOrder(Order order[], int n) {
    char code[20];
    while(getchar() != '\n');

    printf("Nhap ma don hang can tim: ");
    fgets(code, sizeof(code), stdin);
    removeNewline(code);

    for(int i = 0; i < n; i++) {
        if(strcmp(order[i].orderCode, code) == 0) {

            printf("\n%-15s %-20s %-12s %-12s %-15s\n",
                   "Ma Don", "Khach Hang", "Ngay Dat", "Tong Tien", "Trang Thai");
            printf("-------------------------------------------------------------------------------\n");

            printf("%-15s %-20s %02d/%02d/%04d   %-12.2lf %-15s\n",
                   order[i].orderCode,
                   order[i].customerName,
                   order[i].orderDate.day,
                   order[i].orderDate.month,
                   order[i].orderDate.year,
                   order[i].total,
                   order[i].status);
            return;
        }
    }
    printf("Khong tim thay don hang.\n");
}

int main() {
    Order order[100];
    int n = 0, choice;

    do {
        printf("\n=========== MENU ===========\n");
        printf("1. Nhap don hang\n");
        printf("2. Hien thi danh sach\n");
        printf("3. Cap nhat trang thai\n");
        printf("4. Xoa don hang\n");
        printf("5. Sap xep theo tong tien\n");
        printf("6. Tim kiem don hang\n");
        printf("7. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: inputOrder(order, &n); break;
            case 2: outputOrder(order, n); break;
            case 3: updateOrderStatus(order, n); break;
            case 4: deleteOrder(order, &n); break;
            case 5: sortOrder(order, n); break;
            case 6: searchOrder(order, n); break;
            case 7: printf("Thoat.\n"); break;
            default: printf("Lua chon khong hop le.\n");
        }

    } while(choice != 7);

    return 0;
}
