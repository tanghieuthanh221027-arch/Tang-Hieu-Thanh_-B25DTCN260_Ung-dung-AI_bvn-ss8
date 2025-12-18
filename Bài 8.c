#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

/**
 * Doc du lieu sinh vien tu mot file va luu vao mang students.
 *
 * Tham so:
 *  - filename: ten file chua du lieu sinh vien (vd: "classA.txt")
 *  - students: mang de luu cac sinh vien doc duoc
 *  - maxSize: so luong phan tu toi da mang co the chua
 *
 * Tra ve:
 *  - So luong sinh vien doc duoc tu file (>= 0)
 *
 * Dinh dang file:
 *  - Moi dong la 1 sinh vien:
 *      id name age gpa
 *    Vi du:
 *      1 NguyenVanA 20 3.2
 */
int loadStudentsFromFile(const char *filename, Student students[], int maxSize) {
    // Mo file de doc ("r" = read)
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        // Neu mo file that bai, bao loi va tra ve 0 sinh vien
        printf("Khong the mo file '%s'. Kiem tra lai ten file hoac duong dan.\n", filename);
        return 0;
    }

    int count = 0;

    // Doc tung dong trong file cho den khi:
    //  - Het file (EOF)
    //  - Hoac da doc du maxSize sinh vien
    while (count < maxSize) {
        // Doc 1 dong voi dinh dang: id name age gpa
        // fscanf tra ve so truong doc duoc thanh cong, o day can 4 truong
        int result = fscanf(f,
                            "%d %49s %d %f",
                            &students[count].id,
                            students[count].name,
                            &students[count].age,
                            &students[count].gpa);

        // Neu khong doc duoc 4 truong, co the da het file hoac dong bi loi
        if (result != 4) {
            break;
        }

        count++; // Tang so sinh vien doc duoc
    }

    // Dong file sau khi doc xong
    fclose(f);

    return count;
}

/**
 * In danh sach sinh vien ra man hinh theo dang bang.
 */
void printStudents(Student students[], int n) {
    if (n == 0) {
        printf("Danh sach sinh vien rong (khong co du lieu de hien thi).\n");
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
    // Mang Student de luu du lieu doc tu bat ky file lop nao
    Student students[100];

    // Bien luu ten file nguoi dung nhap (vi du: "classA.txt")
    char filename[100];

    // Huong dan nguoi dung nhap ten file
    printf("Cac file lop co san: classA.txt, classB.txt, classC.txt\n");
    printf("Moi nhap ten file lop muon doc (vd: classA.txt): ");

    // scanf("%s", ...) se doc chuoi khong co khoang trang
    scanf("%99s", filename);

    // Goi ham doc du lieu tu file vua nhap
    // => Ham nay co the xu ly DUOC NHIEU FILE KHAC NHAU
    //    (classA.txt, classB.txt, classC.txt, ...),
    //    chi can truyen dung ten file tu nguoi dung.
    int n = loadStudentsFromFile(filename, students, 100);

    printf("\nSo sinh vien doc duoc tu file '%s': %d\n", filename, n);

    // In danh sach sinh vien neu co
    printf("\nDanh sach sinh vien trong file '%s':\n", filename);
    printStudents(students, n);

    return 0;
}
