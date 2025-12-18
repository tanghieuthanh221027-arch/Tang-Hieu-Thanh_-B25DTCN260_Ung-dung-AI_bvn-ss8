#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

/**
 * Hoan doi vi tri 2 sinh vien
 */
void swapStudent(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

/**
 * Sap xep mang sinh vien theo GPA giam dan bang thuat toan Bubble Sort.
 *
 * Logic:
 * - Duyet mang nhieu lan (vong for i).
 * - Moi lan, duyet qua cac cap phan tu ke nhau (vong for j).
 * - Neu GPA phan tu truoc < GPA phan tu sau thi doi cho 2 phan tu.
 * - Sau moi vong lap, phan tu co GPA lon nhat trong doan chua sap xep
 *   se "noi" ve cuoi doan do.
 */
void bubbleSortByGpaDesc(Student students[], int n) {
    int i, j;
    int swapped;

    for (i = 0; i < n - 1; i++) {
        swapped = 0;
        // Sau i lan, i phan tu cuoi da o dung vi tri
        for (j = 0; j < n - 1 - i; j++) {
            // Sap xep giam dan: neu GPA[j] < GPA[j+1] thi doi cho
            if (students[j].gpa < students[j + 1].gpa) {
                swapStudent(&students[j], &students[j + 1]);
                swapped = 1;
            }
        }
        // Neu khong co lan doi cho nao, mang da sap xep, thoat som
        if (!swapped) {
            break;
        }
    }
}

void printStudents(const char *title, Student students[], int n) {
    printf("\n%s\n", title);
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
    // Test case 1: GPA ngau nhien
    Student randomList[] = {
        {1, "A", 20, 2.5},
        {2, "B", 21, 3.8},
        {3, "C", 19, 3.0},
        {4, "D", 22, 1.9},
        {5, "E", 20, 3.5}
    };
    int nRandom = sizeof(randomList) / sizeof(randomList[0]);

    printStudents("Test 1: GPA ngau nhien - Truoc khi sap xep", randomList, nRandom);
    bubbleSortByGpaDesc(randomList, nRandom);
    printStudents("Test 1: GPA ngau nhien - Sau khi sap xep (GPA giam dan)", randomList, nRandom);

    // Test case 2: GPA bang nhau
    Student equalGpaList[] = {
        {1, "A", 20, 3.0},
        {2, "B", 21, 3.0},
        {3, "C", 19, 3.0},
        {4, "D", 22, 3.0}
    };
    int nEqual = sizeof(equalGpaList) / sizeof(equalGpaList[0]);

    printStudents("Test 2: GPA bang nhau - Truoc khi sap xep", equalGpaList, nEqual);
    bubbleSortByGpaDesc(equalGpaList, nEqual);
    printStudents("Test 2: GPA bang nhau - Sau khi sap xep (khong thay doi thu tu)", equalGpaList, nEqual);

    // Test case 3: GPA tang dan san
    Student ascendingGpaList[] = {
        {1, "A", 20, 1.5},
        {2, "B", 21, 2.0},
        {3, "C", 19, 2.5},
        {4, "D", 22, 3.0},
        {5, "E", 20, 3.5}
    };
    int nAsc = sizeof(ascendingGpaList) / sizeof(ascendingGpaList[0]);

    printStudents("Test 3: GPA tang dan san - Truoc khi sap xep", ascendingGpaList, nAsc);
    bubbleSortByGpaDesc(ascendingGpaList, nAsc);
    printStudents("Test 3: GPA tang dan san - Sau khi sap xep (GPA giam dan)", ascendingGpaList, nAsc);

    return 0;
}
