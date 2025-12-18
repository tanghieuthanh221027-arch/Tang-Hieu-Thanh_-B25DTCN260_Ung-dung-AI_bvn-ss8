#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Hàm ð?c d? li?u sinh viên t? file vào m?ng
int loadFromFile(Student students[], int maxSize, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Khong the mo file %s de doc!\n", filename);
        return 0;
    }

    int count = 0;
    while (count < maxSize &&
           fscanf(f, "%d %49s %d %f",
                  &students[count].id,
                  students[count].name,
                  &students[count].age,
                  &students[count].gpa) == 4) {
        count++;
    }

    fclose(f);
    return count;  // tr? v? s? sinh viên ð? ð?c ðý?c
}

int main() {
    Student students[100];
    int n;
    const char *filename = "students.txt";

    // Ð?c d? li?u t? file vào m?ng
    n = loadFromFile(students, 100, filename);

    if (n == 0) {
        printf("Khong co du lieu sinh vien trong file hoac khong doc duoc!\n");
        return 0;
    }

    // In danh sách sinh viên ra màn h?nh
    printf("Danh sach sinh vien doc tu file:\n");
    printf("%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("-------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    return 0;
}
