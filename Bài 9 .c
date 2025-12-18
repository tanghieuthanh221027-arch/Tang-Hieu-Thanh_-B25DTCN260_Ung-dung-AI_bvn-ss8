#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

/**
 * Them mot sinh vien moi vao mang students.
 *
 * Tham so:
 *  - students: mang sinh vien hien tai
 *  - n: con tro den so luong sinh vien hien tai (se duoc cap nhat neu them thanh cong)
 *  - maxSize: so luong sinh vien toi da mang co the chua
 *  - newStudent: sinh vien moi can them
 *
 * Tra ve:
 *  - 1  : them thanh cong
 *  - 0  : khong them duoc do ID bi trung voi sinh vien da ton tai
 *  - -1 : khong them duoc do mang da day (vuot qua maxSize)
 */
int addStudent(Student students[], int *n, int maxSize, Student newStudent) {
    // Kiem tra mang da day chua
    if (*n >= maxSize) {
        return -1;  // mang da day
    }

    // Kiem tra trung ID
    for (int i = 0; i < *n; i++) {
        if (students[i].id == newStudent.id) {
            return 0;   // trung ID
        }
    }

    // Neu khong trung ID va con cho trong -> them vao cuoi mang
    students[*n] = newStudent;
    (*n)++;  // tang so luong sinh vien
    return 1;
}

/**
 * Xoa sinh vien theo ID trong mang students.
 *
 * Tham so:
 *  - students: mang sinh vien hien tai
 *  - n: con tro den so luong sinh vien hien tai (se duoc cap nhat neu xoa thanh cong)
 *  - id: ma so sinh vien can xoa
 *
 * Tra ve:
 *  - 1 : xoa thanh cong (tim thay ID va da xoa)
 *  - 0 : khong tim thay sinh vien co ID can xoa
 */
int deleteStudentById(Student students[], int *n, int id) {
    int index = -1;

    // Tim vi tri sinh vien co ID can xoa
    for (int i = 0; i < *n; i++) {
        if (students[i].id == id) {
            index = i;
            break;
        }
    }

    // Neu khong tim thay
    if (index == -1) {
        return 0;
    }

    // Dich cac phan tu sau index ve truoc 1 vi tri
    for (int i = index; i < *n - 1; i++) {
        students[i] = students[i + 1];
    }

    (*n)--;  // giam so luong sinh vien
    return 1;
}

void printStudents(const char *title, Student students[], int n) {
    printf("\n%s\n", title);
    if (n == 0) {
        printf("Danh sach rong.\n");
        return;
    }

    printf("%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }
}

int main() {
    // Khoi tao san 3 sinh vien
    Student students[10] = {
        {1, "Nguyen Van A", 20, 3.2},
        {2, "Tran Thi B",   21, 3.6},
        {3, "Le Van C",     19, 2.9}
    };
    int n = 3;
    int maxSize = 10;

    printStudents("Danh sach ban dau:", students, n);

    // ===== Test case: Them sinh vien ID moi (khong trung) =====
    Student sNew1 = {4, "Pham Van D", 22, 3.1};
    int resAdd1 = addStudent(students, &n, maxSize, sNew1);
    printf("\nTest 1: Them sinh vien ID = %d (khong trung)\n", sNew1.id);
    if (resAdd1 == 1) {
        printf("Them thanh cong.\n");
    } else {
        printf("Them that bai. Ma loi: %d\n", resAdd1);
    }
    printStudents("Sau Test 1:", students, n);

    // ===== Test case: Them sinh vien ID trung =====
    Student sNew2 = {2, "Trung ID", 20, 2.5};  // ID = 2 da ton tai
    int resAdd2 = addStudent(students, &n, maxSize, sNew2);
    printf("\nTest 2: Them sinh vien ID = %d (trung ID voi sinh vien da co)\n", sNew2.id);
    if (resAdd2 == 1) {
        printf("Them thanh cong (khong mong doi).\n");
    } else if (resAdd2 == 0) {
        printf("Them that bai: ID bi trung.\n");
    } else if (resAdd2 == -1) {
        printf("Them that bai: Mang da day.\n");
    }
    printStudents("Sau Test 2 (khong thay doi vi trung ID):", students, n);

    // ===== Test case: Xoa sinh vien voi ID ton tai =====
    int deleteId1 = 3;
    int resDel1 = deleteStudentById(students, &n, deleteId1);
    printf("\nTest 3: Xoa sinh vien co ID = %d (ton tai)\n", deleteId1);
    if (resDel1 == 1) {
        printf("Xoa thanh cong.\n");
    } else {
        printf("Xoa that bai: Khong tim thay ID.\n");
    }
    printStudents("Sau Test 3:", students, n);

    // ===== Test case: Xoa sinh vien voi ID khong ton tai =====
    int deleteId2 = 99;
    int resDel2 = deleteStudentById(students, &n, deleteId2);
    printf("\nTest 4: Xoa sinh vien co ID = %d (khong ton tai)\n", deleteId2);
    if (resDel2 == 1) {
        printf("Xoa thanh cong (khong mong doi).\n");
    } else {
        printf("Xoa that bai: Khong tim thay ID %d.\n", deleteId2);
    }
    printStudents("Sau Test 4 (khong thay doi):", students, n);

    return 0;
}
