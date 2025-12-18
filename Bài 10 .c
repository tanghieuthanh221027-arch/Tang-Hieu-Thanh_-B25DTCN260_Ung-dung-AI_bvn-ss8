#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100

// C?u trúc sinh viên
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

/**
 * In danh sách sinh viên ra màn h?nh.
 *
 * Tham s?:
 *  - title: tiêu ð? ð? bi?t ðang in danh sách g?
 *  - students: m?ng sinh viên
 *  - n: s? lý?ng sinh viên hi?n có
 */
void printStudents(const char *title, Student students[], int n) {
    printf("\n=== %s ===\n", title);
    if (n == 0) {
        printf("Danh sach sinh vien rong.\n");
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

/**
 * Thêm m?t sinh viên m?i vào m?ng.
 *
 * Logic:
 *  - Ki?m tra m?ng ð? ð?y chýa (so v?i MAX_STUDENTS).
 *  - Ki?m tra ID có b? trùng v?i sinh viên ð? t?n t?i không.
 *  - N?u h?p l? th? thêm vào cu?i m?ng và tãng s? lý?ng n.
 *
 * Tr? v?:
 *  - 1  : thêm thành công
 *  - 0  : trùng ID
 *  - -1 : m?ng ð?y
 */
int addStudent(Student students[], int *n, int maxSize, Student newStudent) {
    if (*n >= maxSize) {
        return -1; // m?ng ð?y
    }

    // Ki?m tra trùng ID
    for (int i = 0; i < *n; i++) {
        if (students[i].id == newStudent.id) {
            return 0; // trùng ID
        }
    }

    // Thêm vào cu?i
    students[*n] = newStudent;
    (*n)++;
    return 1;
}

/**
 * Xóa sinh viên theo ID.
 *
 * Logic:
 *  - T?m v? trí sinh viên có ID c?n xóa.
 *  - N?u không t?m th?y => tr? 0.
 *  - N?u t?m th?y:
 *      + D?ch các ph?n t? phía sau lên 1 v? trí ð? "l?p ch? tr?ng".
 *      + Gi?m s? lý?ng n.
 *
 * Tr? v?:
 *  - 1 : xóa thành công
 *  - 0 : không t?m th?y ID
 */
int deleteStudentById(Student students[], int *n, int id) {
    int index = -1;

    // T?m ch? s? c?a sinh viên c?n xóa
    for (int i = 0; i < *n; i++) {
        if (students[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        return 0; // không t?m th?y
    }

    // D?ch các ph?n t? sau index lên trý?c
    for (int i = index; i < *n - 1; i++) {
        students[i] = students[i + 1];
    }

    (*n)--;
    return 1;
}

/**
 * T?m ki?m sinh viên theo ID.
 *
 * Logic:
 *  - Duy?t qua m?ng, n?u ph?n t? nào có id == id c?n t?m th? tr? v? con tr? t?i ph?n t? ðó.
 *  - N?u duy?t h?t mà không th?y th? tr? v? NULL.
 *
 * Tr? v?:
 *  - Con tr? Student* n?u t?m th?y
 *  - NULL n?u không t?m th?y
 */
Student* findStudentById(Student students[], int n, int id) {
    if (id <= 0) {
        return NULL; // ID không h?p l?
    }

    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            return &students[i];
        }
    }
    return NULL;
}

/**
 * Tính GPA trung b?nh c?a danh sách sinh viên.
 *
 * Logic:
 *  - N?u n <= 0 => không có sinh viên => tr? v? 0.0.
 *  - C?ng d?n t?t c? GPA, chia cho n.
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

/**
 * Hoán ð?i 2 sinh viên (ph?c v? cho s?p x?p).
 */
void swapStudent(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

/**
 * S?p x?p danh sách sinh viên theo GPA gi?m d?n b?ng Bubble Sort.
 *
 * Logic Bubble Sort:
 *  - Duy?t m?ng nhi?u l?n.
 *  - M?i l?n duy?t, so sánh 2 ph?n t? k? nhau:
 *      + N?u GPA trý?c < GPA sau (v? ta mu?n gi?m d?n) th? ð?i ch?.
 *  - Sau m?i lý?t, ph?n t? có GPA l?n nh?t trong ðo?n chýa s?p x?p
 *    "n?i" v? cu?i ðo?n ðó.
 *  - Dùng bi?n swapped ð? n?u 1 lý?t không có ð?i ch? nào th? d?ng s?m.
 */
void bubbleSortByGpaDesc(Student students[], int n) {
    int i, j;
    int swapped;

    for (i = 0; i < n - 1; i++) {
        swapped = 0;
        for (j = 0; j < n - 1 - i; j++) {
            if (students[j].gpa < students[j + 1].gpa) {
                swapStudent(&students[j], &students[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped) {
            break; // ð? s?p x?p xong
        }
    }
}

/**
 * Lýu danh sách sinh viên vào file (vd: students.txt).
 *
 * Logic:
 *  - M? file ? ch? ð? ghi ("w").
 *  - Ghi tiêu ð? b?ng cho d? ð?c.
 *  - Ghi t?ng sinh viên thành 1 d?ng d?ng b?ng.
 */
void saveToFile(Student students[], int n, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Khong the mo file %s de ghi!\n", filename);
        return;
    }

    fprintf(f, "%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    fprintf(f, "-------------------------------------------------\n");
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

/**
 * Ð?c d? li?u sinh viên t? file ðõn gi?n (m?i d?ng: id name age gpa).
 *
 * D?ng file:
 *  1 NguyenVanA 20 3.2
 *  2 TranThiB   21 3.5
 *
 * Logic:
 *  - M? file ? ch? ð? ð?c ("r").
 *  - Dùng fscanf ð?c l?n lý?t t?ng d?ng.
 *  - D?ng khi:
 *      + Không ð?c ð? 4 trý?ng
 *      + Ho?c ð?t maxSize
 *  - Tr? v? s? sinh viên ð?c ðý?c.
 */
int loadSimpleFromFile(const char *filename, Student students[], int maxSize) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Khong the mo file %s de doc!\n", filename);
        return 0;
    }

    int count = 0;
    while (count < maxSize) {
        int r = fscanf(f, "%d %49s %d %f",
                       &students[count].id,
                       students[count].name,
                       &students[count].age,
                       &students[count].gpa);
        if (r != 4) {
            break; // h?t file ho?c l?i d?ng
        }
        count++;
    }

    fclose(f);
    return count;
}

/**
 * Ð?c sinh viên t? m?t file l?p b?t k? (classA.txt, classB.txt, classC.txt, ...).
 *
 * Logic:
 *  - Ngý?i dùng nh?p tên file.
 *  - G?i l?i hàm loadSimpleFromFile v?i filename ðó.
 *  - In k?t qu? ð?c ðý?c.
 */
void loadFromClassFile() {
    char filename[100];
    Student tempStudents[MAX_STUDENTS];

    printf("Nhap ten file lop (vd: classA.txt): ");
    scanf("%99s", filename);

    int n = loadSimpleFromFile(filename, tempStudents, MAX_STUDENTS);
    printf("Doc duoc %d sinh vien tu file %s\n", n, filename);
    printStudents("Danh sach sinh vien trong file lop", tempStudents, n);
}

/**
 * Hi?n th? menu ch?c nãng.
 */
void printMenu() {
    printf("\n===== MENU QUAN LY SINH VIEN =====\n");
    printf("1. Hien thi danh sach sinh vien\n");
    printf("2. Them sinh vien moi\n");
    printf("3. Xoa sinh vien theo ID\n");
    printf("4. Tim sinh vien theo ID\n");
    printf("5. Tinh GPA trung binh\n");
    printf("6. Sap xep theo GPA giam dan (Bubble Sort)\n");
    printf("7. Luu danh sach vao file students.txt\n");
    printf("8. Doc danh sach tu file don gian (students_data.txt)\n");
    printf("9. Doc sinh vien tu file lop (classA.txt, classB.txt, ...)\n");
    printf("0. Thoat\n");
    printf("Chon: ");
}

int main() {
    // T?o s?n 10 sinh viên gi? l?p ð? test
    Student students[MAX_STUDENTS] = {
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
    int n = 10; // hi?n có 10 sinh viên gi? l?p

    int choice;
    do {
        printMenu();
        scanf("%d", &choice);

        if (choice == 1) {
            // 1. Hi?n th? danh sách sinh viên
            printStudents("Danh sach sinh vien hien tai", students, n);

        } else if (choice == 2) {
            // 2. Thêm sinh viên m?i
            Student s;
            printf("Nhap ID: ");
            scanf("%d", &s.id);
            printf("Nhap ten (khong dau, khong khoang trang): ");
            scanf("%49s", s.name);
            printf("Nhap tuoi: ");
            scanf("%d", &s.age);
            printf("Nhap GPA: ");
            scanf("%f", &s.gpa);

            int res = addStudent(students, &n, MAX_STUDENTS, s);
            if (res == 1) {
                printf("Them sinh vien thanh cong.\n");
            } else if (res == 0) {
                printf("Them that bai: ID bi trung.\n");
            } else {
                printf("Them that bai: Danh sach da day.\n");
            }

        } else if (choice == 3) {
            // 3. Xóa sinh viên theo ID
            int id;
            printf("Nhap ID can xoa: ");
            scanf("%d", &id);
            int res = deleteStudentById(students, &n, id);
            if (res == 1) {
                printf("Xoa thanh cong sinh vien co ID = %d\n", id);
            } else {
                printf("Khong tim thay sinh vien co ID = %d\n", id);
            }

        } else if (choice == 4) {
            // 4. T?m sinh viên theo ID
            int id;
            printf("Nhap ID can tim: ");
            scanf("%d", &id);
            Student *p = findStudentById(students, n, id);
            if (p != NULL) {
                printf("Tim thay sinh vien:\n");
                printf("ID: %d, Name: %s, Age: %d, GPA: %.2f\n",
                       p->id, p->name, p->age, p->gpa);
            } else {
                printf("Khong tim thay sinh vien co ID = %d\n", id);
            }

        } else if (choice == 5) {
            // 5. Tính GPA trung b?nh
            float avg = calculateAverageGPA(students, n);
            if (n == 0) {
                printf("Danh sach rong, khong co GPA trung binh.\n");
            } else {
                printf("GPA trung binh cua %d sinh vien: %.2f\n", n, avg);
            }

        } else if (choice == 6) {
            // 6. S?p x?p theo GPA gi?m d?n
            bubbleSortByGpaDesc(students, n);
            printf("Da sap xep danh sach theo GPA giam dan.\n");

        } else if (choice == 7) {
            // 7. Lýu danh sách vào file students.txt
            saveToFile(students, n, "students.txt");

        } else if (choice == 8) {
            // 8. Ð?c danh sách t? file ðõn gi?n (m?i d?ng: id name age gpa)
            //    Ví d? file: students_data.txt
            Student loaded[MAX_STUDENTS];
            int loadedCount = loadSimpleFromFile("students_data.txt", loaded, MAX_STUDENTS);
            printf("Doc duoc %d sinh vien tu file students_data.txt\n", loadedCount);
            printStudents("Danh sach doc tu students_data.txt", loaded, loadedCount);

        } else if (choice == 9) {
            // 9. Ð?c sinh viên t? file l?p (tên file do ngý?i dùng nh?p)
            loadFromClassFile();

        } else if (choice == 0) {
            // 0. Thoát
            printf("Thoat chuong trinh.\n");

        } else {
            printf("Lua chon khong hop le, vui long nhap lai.\n");
        }

    } while (choice != 0); // Menu l?p cho ð?n khi ch?n 0

    return 0;
}
