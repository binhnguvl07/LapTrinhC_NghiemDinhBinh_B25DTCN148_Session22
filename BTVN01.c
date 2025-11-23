#include <stdio.h>
#include <string.h>

void removeEnter(char *c){
    c[strcspn(c, "\n")] = 0;
}

typedef struct {
    char name[50];
    int age;
    float grade;
}Student;

void studentsInfo(Student students[], int *n) {
    printf("Nhap so luong hoc sinh: ");
    scanf("%d", n);
    getchar();

    for(int i = 0; i < *n; i++) {
        printf("Nhap ten hoc sinh: ");
        fgets(students[i].name, sizeof(students[i].name), stdin);
        removeEnter(students[i].name);

        printf("Nhap tuoi: ");
        scanf("%d", &students[i].age);
        getchar();

        printf("Nhap diem: ");
        scanf("%f", &students[i].grade);
        getchar();
    }
}

void printInfo(Student students[], int n) {

    printf("+---------------------- Danh Sach Hoc Sinh Thi Dau Blox Fruits ----------------------+\n");
    for(int i = 0; i < n; i++) {
        printf("| Ten: %-20s | Tuoi: %-3d | Diem: %-5.2f |\n",
               students[i].name, students[i].age, students[i].grade);
    }
    printf("+------------------------------------------------------------------------------------+\n");
}

void averageGrade(Student students[], int n) {
    float sum = 0;
    for(int i = 0; i < n; i++) {
        sum += students[i].grade;
    }
    printf("Diem trung binh cua tat ca hoc sinh la: %.2f\n", sum / n);
}

int main() {
    Student students[100];
    int n = 0;
    int choice;

    do {
        printf("\n======== MENU ========\n");
        printf("1. Nhap thong tin hoc sinh\n");
        printf("2. Hien thi thong tin hoc sinh\n");
        printf("3. Tinh diem trung binh tat ca hoc sinh\n");
        printf("4. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);
        getchar();

        switch(choice) {
            case 1:
                studentsInfo(students, &n);
                break;
            case 2:
                printInfo(students, n);
                break;
            case 3:
                averageGrade(students, n);
                break;
            case 4:
                printf("Da thoat chuong trinh\n");
                break;
            default:
                printf("Vui long nhap tu 1 den 4\n");
        }
    } while(choice != 4);

    return 0;
}
