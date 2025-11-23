#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    char phoneNumber[15];
    char email[50];
} Contact;

void trimNewline(char *str) {
    str[strcspn(str, "\n")] = '\0';
}

void addContact(Contact contacts[], int *n) {
    getchar();
    printf("Nhap ten: ");
    fgets(contacts[*n].name, sizeof(contacts[*n].name), stdin);
    trimNewline(contacts[*n].name);

    printf("Nhap so dien thoai: ");
    fgets(contacts[*n].phoneNumber, sizeof(contacts[*n].phoneNumber), stdin);
    trimNewline(contacts[*n].phoneNumber);

    printf("Nhap email: ");
    fgets(contacts[*n].email, sizeof(contacts[*n].email), stdin);
    trimNewline(contacts[*n].email);

    (*n)++;
    printf("Them lien he thanh cong.\n");
}

void showContacts(Contact contacts[], int n) {
    if(n == 0) {
        printf("Danh sach lien he rong.\n");
        return;
    }

    printf("\n================= DANH SACH LIEN HE =================\n");
    printf("| %-3s | %-20s | %-12s | %-25s |\n", "STT", "Ten", "So DT", "Email");
    printf("-----------------------------------------------------\n");

    for(int i = 0; i < n; i++) {
        printf("| %-3d | %-20s | %-12s | %-25s |\n",
               i + 1, contacts[i].name, contacts[i].phoneNumber, contacts[i].email);
    }

    printf("=====================================================\n");
}

void searchByName(Contact contacts[], int n) {
    if(n == 0) {
        printf("Danh sach lien he rong.\n");
        return;
    }

    getchar();
    char name[50];
    printf("Nhap ten can tim: ");
    fgets(name, sizeof(name), stdin);
    trimNewline(name);

    int found = 0;
    printf("\nKet qua tim kiem:\n");

    for(int i = 0; i < n; i++) {
        if(strcmp(contacts[i].name, name) == 0) {
            printf("-----------------------------------------\n");
            printf("Ten          : %s\n", contacts[i].name);
            printf("So dien thoai: %s\n", contacts[i].phoneNumber);
            printf("Email        : %s\n", contacts[i].email);
            printf("-----------------------------------------\n");
            found = 1;
        }
    }

    if(!found) {
        printf("Khong tim thay lien he.\n");
    }
}

void deleteByName(Contact contacts[], int *n) {
    if(*n == 0) {
        printf("Danh sach lien he rong.\n");
        return;
    }

    getchar();
    char name[50];
    printf("Nhap ten can xoa: ");
    fgets(name, sizeof(name), stdin);
    trimNewline(name);

    int found = 0;

    for(int i = 0; i < *n; i++) {
        if(strcmp(contacts[i].name, name) == 0) {
            for(int j = i; j < *n - 1; j++) {
                contacts[j] = contacts[j + 1];
            }
            (*n)--;

            printf("Da xoa lien he '%s'.\n", name);
            found = 1;
            break;
        }
    }

    if(!found) {
        printf("Khong tim thay lien he.\n");
    }
}

int main() {
    Contact contacts[100];
    int n = 0;
    int choice;

    do {
        printf("\n================== MENU ==================\n");
        printf("1. Them lien he moi\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("5. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addContact(contacts, &n); break;
            case 2: showContacts(contacts, n); break;
            case 3: searchByName(contacts, n); break;
            case 4: deleteByName(contacts, &n); break;
            case 5: printf("Da thoat chuong trinh.\n"); break;
            default: printf("Vui long nhap tu 1 den 5.\n");
        }

    } while(choice != 5);

    return 0;
}
