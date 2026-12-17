#include <iostream>
#include <string>

using namespace std;

// Структура предметной области: Авиарейс (Вариант 3)
struct Flight {
    string flightNumber; // Номер рейса
    string destination;  // Пункт назначения
    int duration;        // Время в пути в минутах
    double ticketPrice;  // Цена билета
};

// Структура узла односвязного списка
struct Node {
    Flight data;
    Node* next;
};

// 1. Добавление элемента в начало списка
void pushFront(Node*& head, const Flight& newFlight) {
    Node* newNode = new Node;
    newNode->data = newFlight;
    newNode->next = head;
    head = newNode;
}

// 2. Вывод всего списка на экран
void printList(const Node* head) {
    if (head == nullptr) {
        cout << "Список рейсов пуст.\n";
        return;
    }

    const Node* current = head;
    int index = 1;
    cout << "=== Расписание авиарейсов ===\n";
    while (current != nullptr) {
        cout << index << ". Рейс: " << current->data.flightNumber
             << " | Назначение: " << current->data.destination
             << " | Время в пути: " << current->data.duration << " мин"
             << " | Цена: " << current->data.ticketPrice << " руб.\n";
        current = current->next;
        index++;
    }
    cout << "=============================\n\n";
}

// 3. Индивидуальное задание: поиск рейса с минимальным временем в пути до указанного города
void findFastestFlight(const Node* head, const string& targetCity) {
    const Node* current = head;
    const Node* bestFlight = nullptr;

    while (current != nullptr) {
        if (current->data.destination == targetCity) {
            if (bestFlight == nullptr || current->data.duration < bestFlight->data.duration) {
                bestFlight = current;
            }
        }
        current = current->next;
    }

    if (bestFlight != nullptr) {
        cout << "Самый быстрый рейс в город " << targetCity << ":\n"
             << "Рейс " << bestFlight->data.flightNumber
             << ", время в пути: " << bestFlight->data.duration << " мин"
             << ", цена билета: " << bestFlight->data.ticketPrice << " руб.\n\n";
    } else {
        cout << "Рейсы в город \"" << targetCity << "\" не найдены.\n\n";
    }
}

// 4. Полное освобождение динамической памяти
void deleteList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    setlocale(LC_ALL, "rus");

    Node* head = nullptr; // Изначально список пуст

    // Заполняем список 5 тестовыми рейсами через pushFront
    pushFront(head, {"SU-1530", "Москва", 260, 12500.0});
    pushFront(head, {"S7-2614", "Москва", 245, 11800.0});
    pushFront(head, {"UT-452", "Сургут", 110, 8400.0});
    pushFront(head, {"DP-512", "Санкт-Петербург", 290, 9900.0});
    pushFront(head, {"N4-318", "Москва", 275, 10200.0});

    // Выводим весь список
    printList(head);

    // Выполняем индивидуальное задание (поиск самого быстрого рейса в Москву)
    string searchCity = "Москва";
    findFastestFlight(head, searchCity);

    // Обязательная очистка памяти перед завершением программы
    deleteList(head);

    return 0;
}

