#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

/**
 * Tim kiem sinh vien theo ID trong mang students.
 *
 * Tham so:
 *  - students: mang sinh vien
 *  - n: so luong sinh vien trong mang
 *  - id: ma so sinh vien can tim
 *
 * Tra ve:
 *  - Con tro toi sinh vien neu tim thay
 *  - NULL neu khong tim thay hoac id khong hop le
 */
Student* findStudentById(Student students[], int n, int id) {
    if (id <= 0) {
        // ID am hoac 0 la khong hop le
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            return &students[i];
        }
    }
    return NULL;
}

int main() {
    // Khoi tao san 3 sinh vien
    Student students[3] = {
        {1, "Nguyen Van A", 20, 3.2},
        {2, "Tran Thi B",   21, 3.6},
        {3, "Le Van C",     19, 2.9}
    };
    int n = 3;

    // In danh sach sinh vien
    printf("Danh sach sinh vien:\n");
    printf("%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    printf("\n===== TEST CASE TIM KIEM THEO ID =====\n");

    // Test case 1: ID ton tai
    int testId1 = 2;
    printf("\nTest 1: Tim ID = %d (ID ton tai)\n", testId1);
    Student *found1 = findStudentById(students, n, testId1);
    if (found1 != NULL) {
        printf("Tim thay sinh vien:\n");
        printf("ID: %d, Name: %s, Age: %d, GPA: %.2f\n",
               found1->id, found1->name, found1->age, found1->gpa);
    } else {
        printf("Khong tim thay sinh vien co ID = %d\n", testId1);
    }

    // Test case 2: ID khong ton tai
    int testId2 = 99;
    printf("\nTest 2: Tim ID = %d (ID khong ton tai)\n", testId2);
    Student *found2 = findStudentById(students, n, testId2);
    if (found2 != NULL) {
        printf("Tim thay sinh vien:\n");
        printf("ID: %d, Name: %s, Age: %d, GPA: %.2f\n",
               found2->id, found2->name, found2->age, found2->gpa);
    } else {
        printf("Khong tim thay sinh vien co ID = %d\n", testId2);
    }

    // Test case 3: ID am
    int testId3 = -5;
    printf("\nTest 3: Tim ID = %d (ID am)\n", testId3);
    Student *found3 = findStudentById(students, n, testId3);
    if (found3 != NULL) {
        printf("Tim thay sinh vien:\n");
        printf("ID: %d, Name: %s, Age: %d, GPA: %.2f\n",
               found3->id, found3->name, found3->age, found3->gpa);
    } else {
        printf("Khong tim thay sinh vien co ID = %d (ID khong hop le hoac khong ton tai)\n", testId3);
    }

    return 0;
}
