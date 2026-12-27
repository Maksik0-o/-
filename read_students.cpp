#define _CRT_SECURE_NO_WARNINGS
#include <cstdio>
#include <cstdlib>

struct Student {
    char fio[64];
    char group[16];
    int recordBook;
    int grades[4];
};

struct Node {
    Student data;
    Node* next;
};

int main() {
    FILE* pF = fopen("students.dat", "rb");
    if (!pF) {
        printf("Ошибка: файл students.dat не найден. Сначала запустите Приложение 1.\n");
        return 1;
    }

    int n = 0;
    if (fread(&n, sizeof(int), 1, pF) != 1 || n <= 0) {
        printf("Ошибка: файл пуст или поврежден.\n");
        fclose(pF);
        return 1;
    }

    Node* head = nullptr;
    Node* tail = nullptr;

    for (int i = 0; i < n; i++) {
        Student temp;
        if (fread(&temp, sizeof(Student), 1, pF) != 1) {
            break;
        }
        Node* newNode = new Node{ temp, nullptr };
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    fclose(pF);

    printf("=== Список студентов из файла students.dat ===\n");
    int idx = 1;
    for (Node* cur = head; cur != nullptr; cur = cur->next, idx++) {
        printf("%d) %s | Группа: %s | Зачетка: %d | Оценки: %d, %d, %d, %d\n",
               idx,
               cur->data.fio,
               cur->data.group,
               cur->data.recordBook,
               cur->data.grades[0],
               cur->data.grades[1],
               cur->data.grades[2],
               cur->data.grades[3]);
    }

    while (head) {
        Node* next = head->next;
        delete head;
        head = next;
    }

    return 0;
}
