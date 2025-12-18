#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Hàm lýu danh sách sinh viên vào file
void saveToFile(Student students[], int n, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Khong the mo file %s de ghi!\n", filename);
        return;
    }

    // Ghi tiêu ð? b?ng
    fprintf(f, "%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    fprintf(f, "-------------------------------------------------\n");

    // Ghi t?ng sinh viên
    for (int i = 0; i < n; i++) {
        fprintf(f, "%-5d %-20s %-5d %-5.2f\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }

    fclose(f);
    printf("Da luu danh sach sinh vien vao file %s\n", filename);
}

int main() {
    // Kh?i t?o s?n 3 sinh viên
    Student students[3] = {
        {1, "Nguyen Van A", 20, 3.2},
        {2, "Tran Thi B",   21, 3.6},
        {3, "Le Van C",     19, 2.9}
    };

    int n = 3;
    const char *filename = "students.txt";

    // In danh sách ra màn h?nh
    printf("Danh sach sinh vien (tu mang trong chuong trinh):\n");
    printf("%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    // Lýu vào file
    saveToFile(students, n, filename);

    // Ð?c l?i file và hi?n th? n?i dung
    printf("\nNoi dung trong file %s:\n", filename);
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Khong the mo file %s de doc!\n", filename);
        return 1;
    }

    char line[256];
    while (fgets(line, sizeof(line), f) != NULL) {
        printf("%s", line);
    }

    fclose(f);

    return 0;
}
