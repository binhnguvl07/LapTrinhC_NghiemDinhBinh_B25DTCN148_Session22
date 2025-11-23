//Toi xin loi ban Hien nhma bai 3, 4 khe qua nen toi phai di tham khao code cua may dua khac :,>>//
#include <stdio.h>
#include <string.h>

typedef struct {
    int day;
    int month;
    int year;
} Birthday;

typedef struct {
    char studentId[20];
    char name[50];
    Birthday birthday;
    char address[100];
    char phoneNumber[20];
} Student;

void removeEnter(char *str) {
    str[strcspn(str, "\n")] = '\0';
}

void inputStudent(Student studentList[], int *n) {
    printf("Nhap so luong sinh vien: ");
    scanf("%d", n);
    while(getchar() != '\n');

    for(int i = 0; i < *n; i++) {
        printf("\nNhap sinh vien %d:\n", i + 1);

        printf("Nhap ma sinh vien: ");
        fgets(studentList[i].studentId, sizeof(studentList[i].studentId), stdin);
        removeEnter(studentList[i].studentId);

        printf("Nhap ho va ten sinh vien: ");
        fgets(studentList[i].name, sizeof(studentList[i].name), stdin);
        removeEnter(studentList[i].name);

        printf("Nhap ngay sinh (dd mm yyyy): ");
        scanf("%d %d %d",
              &studentList[i].birthday.day,
              &studentList[i].birthday.month,
              &studentList[i].birthday.year);
        while(getchar() != '\n');

        printf("Nhap dia chi: ");
        fgets(studentList[i].address, sizeof(studentList[i].address), stdin);
        removeEnter(studentList[i].address);

        printf("Nhap so dien thoai: ");
        fgets(studentList[i].phoneNumber, sizeof(studentList[i].phoneNumber), stdin);
        removeEnter(studentList[i].phoneNumber);
    }
}

void outputStudent(Student studentList[], int n) {
    if(n == 0) {
        printf("Danh sach sinh vien rong!\n");
        return;
    }

    printf("\n==================== DANH SACH SINH VIEN ====================\n");
    printf("| %-15s | %-20s | %-10s | %-20s | %-12s |\n",
           "Ma SV", "Ho va ten", "Ngay sinh", "Dia chi", "So dien thoai");
    printf("--------------------------------------------------------------------------\n");

    for(int i = 0; i < n; i++) {
        printf("| %-15s | %-20s | %02d/%02d/%04d | %-20s | %-12s |\n",
               studentList[i].studentId,
               studentList[i].name,
               studentList[i].birthday.day,
               studentList[i].birthday.month,
               studentList[i].birthday.year,
               studentList[i].address,
               studentList[i].phoneNumber);
    }

    printf("==========================================================================\n");
}

int addStudent(Student studentList[], int n) {
    Student newStudent;
    while(getchar() != '\n');

    printf("Nhap ma sinh vien: ");
    fgets(newStudent.studentId, sizeof(newStudent.studentId), stdin);
    removeEnter(newStudent.studentId);

    printf("Nhap ho va ten sinh vien: ");
    fgets(newStudent.name, sizeof(newStudent.name), stdin);
    removeEnter(newStudent.name);

    printf("Nhap ngay sinh (dd mm yyyy): ");
    scanf("%d %d %d", &newStudent.birthday.day, &newStudent.birthday.month, &newStudent.birthday.year);
    while(getchar() != '\n');

    printf("Nhap dia chi: ");
    fgets(newStudent.address, sizeof(newStudent.address), stdin);
    removeEnter(newStudent.address);

    printf("Nhap so dien thoai: ");
    fgets(newStudent.phoneNumber, sizeof(newStudent.phoneNumber), stdin);
    removeEnter(newStudent.phoneNumber);

    studentList[n] = newStudent;
    printf("Them sinh vien thanh cong!\n");
    return n + 1;
}

int deleteStudent(Student studentList[], int n) {
    char id[20];
    while(getchar() != '\n');

    printf("Nhap ma sinh vien can xoa: ");
    fgets(id, sizeof(id), stdin);
    removeEnter(id);

    int found = -1;
    for(int i = 0; i < n; i++) {
        if(strcmp(studentList[i].studentId, id) == 0) {
            found = i;
            break;
        }
    }

    if(found == -1) {
        printf("Khong tim thay sinh vien!\n");
        return n;
    }

    for(int i = found; i < n - 1; i++) {
        studentList[i] = studentList[i + 1];
    }
    printf("Xoa sinh vien thanh cong!\n");
    return n - 1;
}

void updateStudent(Student studentList[], int n) {
    char id[20];
    while(getchar() != '\n');

    printf("Nhap ma sinh vien can cap nhat: ");
    fgets(id, sizeof(id), stdin);
    removeEnter(id);

    int found = -1;
    for(int i = 0; i < n; i++) {
        if(strcmp(studentList[i].studentId, id) == 0) {
            found = i;
            break;
        }
    }

    if(found == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    printf("Nhap ho va ten: ");
    fgets(studentList[found].name, sizeof(studentList[found].name), stdin);
    removeEnter(studentList[found].name);

    printf("Nhap ngay sinh (dd mm yyyy): ");
    scanf("%d %d %d",
          &studentList[found].birthday.day,
          &studentList[found].birthday.month,
          &studentList[found].birthday.year);
    while(getchar() != '\n');

    printf("Nhap dia chi: ");
    fgets(studentList[found].address, sizeof(studentList[found].address), stdin);
    removeEnter(studentList[found].address);

    printf("Nhap so dien thoai: ");
    fgets(studentList[found].phoneNumber, sizeof(studentList[found].phoneNumber), stdin);
    removeEnter(studentList[found].phoneNumber);

    printf("Cap nhat thanh cong!\n");
}

void sortStudents(Student studentList[], int n) {
    for(int i = 0; i < n - 1; i++) {
        for(int j = i + 1; j < n; j++) {
            if(strcmp(studentList[i].name, studentList[j].name) > 0) {
                Student t = studentList[i];
                studentList[i] = studentList[j];
                studentList[j] = t;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}

void searchStudent(Student studentList[], int n) {
    char id[20];
    while(getchar() != '\n');

    printf("Nhap ma sinh vien can tim: ");
    fgets(id, sizeof(id), stdin);
    removeEnter(id);

    for(int i = 0; i < n; i++) {
        if(strcmp(studentList[i].studentId, id) == 0) {
            printf("\nThong tin sinh vien:\n");
            printf("Ma sinh vien: %s\n", studentList[i].studentId);
            printf("Ho va ten   : %s\n", studentList[i].name);
            printf("Ngay sinh   : %02d/%02d/%04d\n",
                   studentList[i].birthday.day,
                   studentList[i].birthday.month,
                   studentList[i].birthday.year);
            printf("Dia chi     : %s\n", studentList[i].address);
            printf("So dien thoai: %s\n", studentList[i].phoneNumber);
            return;
        }
    }

    printf("Khong tim thay sinh vien!\n");
}

int main() {
    Student studentList[100];
    int n = 0;
    int choice;

    do {
        printf("\n===================== MENU =====================\n");
        printf("1. Nhap thong tin sinh vien\n");
        printf("2. Hien thi thong tin sinh vien\n");
        printf("3. Them sinh vien\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("5. Cap nhat thong tin sinh vien\n");
        printf("6. Sap xep theo ten (A–Z)\n");
        printf("7. Tim kiem theo ma sinh vien\n");
        printf("8. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1: inputStudent(studentList, &n); break;
        case 2: outputStudent(studentList, n); break;
        case 3: n = addStudent(studentList, n); break;
        case 4: n = deleteStudent(studentList, n); break;
        case 5: updateStudent(studentList, n); break;
        case 6: sortStudents(studentList, n); break;
        case 7: searchStudent(studentList, n); break;
        case 8: printf("Da thoat chuong trinh!\n"); break;
        default: printf("Vui long nhap tu 1 den 8!\n");
        }

    } while(choice != 8);

    return 0;
}
