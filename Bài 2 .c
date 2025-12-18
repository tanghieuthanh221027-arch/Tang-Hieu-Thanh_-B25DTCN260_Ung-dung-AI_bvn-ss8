#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

int main() {
    Student students[5];
    int n;

    // Nh?p s? lý?ng sinh viên
    do {
        printf("Nhap so luong sinh vien (1 - 5): ");
        scanf("%d", &n);
        if (n < 1 || n > 5) {
            printf("So luong khong hop le, vui long nhap lai!\n");
        }
    } while (n < 1 || n > 5);

    // Xóa b? nh? ð?m sau khi dùng scanf s?
    getchar();

    // Nh?p thông tin cho t?ng sinh viên
    for (int i = 0; i < n; i++) {
        printf("\n=== Sinh vien thu %d ===\n", i + 1);

        printf("Nhap ID: ");
        scanf("%d", &students[i].id);
        getchar(); // xóa kí t? newline sau khi nh?p s?

        printf("Nhap ten: ");
        fgets(students[i].name, sizeof(students[i].name), stdin);
        // Xóa k? t? xu?ng d?ng n?u có
        int len = 0;
        while (students[i].name[len] != '\0') {
            if (students[i].name[len] == '\n') {
                students[i].name[len] = '\0';
                break;
            }
            len++;
        }

        printf("Nhap tuoi: ");
        scanf("%d", &students[i].age);

        printf("Nhap GPA: ");
        scanf("%f", &students[i].gpa);
        getchar(); // xóa newline
    }

    // In tiêu ð? b?ng
    printf("\nDanh sach sinh vien:\n");
    printf("%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("-------------------------------------------------\n");

    // In danh sách sinh viên
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    return 0;
}
