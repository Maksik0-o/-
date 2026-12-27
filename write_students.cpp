#define _CRT_SECURE_NO_WARNINGS
#include <cstdio>
#include <cstdlib>
#include <cstring>

struct Student {
    char fio[64];
    char group[16];
    int recordBook;
    int grades[4];
};

void readLine(char* buf, int size) {
    if (fgets(buf, size, stdin)) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') {
            buf[len - 1] = '\0';
        }
    }
}

int main() {
    int n = 0;
    printf("Введите количество студентов (n): ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Ошибка: некорректное количество студентов.\n");
        return 1;
    }
    getchar();

    Student* students = new Student[n];

    for (int i = 0; i < n; i++) {
        printf("\n--- Студент #%d ---\n", i + 1);

        printf("Ф.И.О.: ");
        readLine(students[i].fio, sizeof(students[i].fio));

        printf("Группа: ");
        readLine(students[i].group, sizeof(students[i].group));

        printf("Номер зачетной книжки: ");
        scanf("%d", &students[i].recordBook);

        printf("4 оценки за сессию (через пробел): ");
        for (int j = 0; j < 4; j++) {
            scanf("%d", &students[i].grades[j]);
        }
        getchar();
    }

    FILE* pF = fopen("students.dat", "wb");
    if (!pF) {
        printf("Ошибка: не удалось создать файл students.dat\n");
        delete[] students;
        return 1;
    }

    fwrite(&n, sizeof(int), 1, pF);
    fwrite(students, sizeof(Student), n, pF);
    fclose(pF);

    printf("\nДанные успешно сохранены в двоичный файл students.dat (%d записей).\n", n);

    delete[] students;
    return 0;
}
