#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

/**
 * Tinh GPA trung binh cua danh sach sinh vien.
 *
 * Tham so:
 *  - students: mang sinh vien
 *  - n: so luong sinh vien trong mang
 *
 * Tra ve:
 *  - Gia tri GPA trung binh (float)
 *  - Neu n <= 0 thi tra ve 0.0 va KHONG tinh (tranh chia cho 0)
 */
float calculateAverageGPA(Student students[], int n) {
    if (n <= 0) {
        return 0.0f;
    }

    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += students[i].gpa;
    }
    return sum / n;
}

int main() {
    // Tao san 10 sinh vien gia lap voi GPA khac nhau
    Student students[10] = {
        {1,  "Nguyen Van A", 20, 2.5},
        {2,  "Nguyen Van B", 21, 3.0},
        {3,  "Nguyen Van C", 22, 3.5},
        {4,  "Nguyen Van D", 19, 2.8},
        {5,  "Nguyen Van E", 20, 3.7},
        {6,  "Nguyen Van F", 21, 1.9},
        {7,  "Nguyen Van G", 22, 2.2},
        {8,  "Nguyen Van H", 19, 3.9},
        {9,  "Nguyen Van I", 20, 2.0},
        {10, "Nguyen Van K", 21, 3.3}
    };
    int n = 10;

    // In danh sach 10 sinh vien
    printf("Danh sach 10 sinh vien:\n");
    printf("%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    // Test case 1: danh sach co 10 sinh vien
    float avgGPA = calculateAverageGPA(students, n);
    printf("\nTest 1: GPA trung binh cua 10 sinh vien: %.2f\n", avgGPA);

    // Test case 2: danh sach rong
    Student emptyList[1];   // mang bat ky, khong dung
    int emptyCount = 0;     // so luong = 0 => danh sach rong
    float avgEmpty = calculateAverageGPA(emptyList, emptyCount);
    printf("Test 2: GPA trung binh cua danh sach rong (n = 0): %.2f\n", avgEmpty);

    return 0;
}
