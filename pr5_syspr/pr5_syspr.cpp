#include <iostream>
using namespace std;

class DoublyLinkedList { // Класс представляющий собой двусвязный список
private:
    struct Node {
        int data;
        Node* next;
        Node* prev;
        Node(int value) : data(value), next(nullptr), prev(nullptr) {}
    };

    Node* head;
    Node* tail;
public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    void push_front(int value) { // Добавление элемента в начало списка
        Node* node = new Node(value);
        if (head == nullptr) {
            head = tail = node;
        }
        else {
            node->next = head;
            head->prev = node;
            head = node;
        }
    }

    void push_back(int value) { // Добавление элемента в конец списка
        Node* node = new Node(value);
        if (tail == nullptr) {
            tail = head = node;
        }
        else {
            node->prev = tail;
            tail->next = node;
            tail = node;
        }
    }

    void pop_front() { // Удаление элемента с начала списка
        if (head == nullptr) {
            cout << "Список пуст" << endl;
        }
        else {
            head = head->next;
            head->prev = nullptr;
            if (head == nullptr) {
                tail = nullptr;
            }
        }
    }

    void pop_back() { // Удаление элемента с конца списка
        if (tail == nullptr) {
            cout << "Список пуст" << endl;
        }
        else {
            tail = tail->prev;
            tail->next = nullptr;
            if (tail == nullptr) {
                head = nullptr;
            }
        }
    }

    void display() { // Вывод всех элементов списка на экран
        Node* node = head;
        if (head == nullptr) {
            cout << "Список пуст" << endl;
        }
        else {
            while (node != nullptr) {
                cout << node->data << " ";
                node = node->next;
            }
            cout << endl;
        }
    }

    void sort() { // Сортировка элементов списка по возрастанию (Bubble Sort)
        if (head == nullptr) {
            cout << "Список пуст" << endl;
        }
        else {
            bool swap = true;
            while (swap) {
                swap = false;
                Node* current = head;
                while (current->next != nullptr) {
                    if (current->data > current->next->data) {
                        int temp = current->data;
                        current->data = current->next->data;
                        current->next->data = temp;
                        swap = true;
                    }
                    current = current->next;
                }
            }
            cout << "Список отсортирован";
        }
    }

    void remove_duplicates() { // Удаление дубликатов элементов в списке
        if (head == nullptr) {
            cout << "Список пуст" << endl;
        }
        else {
            Node* current = head;
            while (current != nullptr && current->next != nullptr) {
                Node* node = current->next;
                while (node != nullptr) {
                    if (node->data == current->data) {
                        Node* duplicate = node;
                        if (node->prev != nullptr) {
                            node->prev->next = node->next;
                        }
                        if (node->next != nullptr) {
                            node->next->prev = node->prev;
                        }
                        if (node == tail) {
                            tail == node->next;
                        }
                        node = node->next;
                        delete duplicate;
                    }
                    else {
                        node = node->next;
                    }
                }
                current = current->next;
            }
        }
    }
};

int main()
{
    setlocale(LC_ALL, "RU");
    DoublyLinkedList list;
    bool menu = true;
    short choice;
    int num;
    while (menu) {
        cout << endl;
        cout << "1 - Добавить элемент в начало" << endl;
        cout << "2 - Добавить элемент в конец" << endl;
        cout << "3 - Удалить элемент с начала" << endl;
        cout << "4 - Удалить элемент с конца" << endl;
        cout << "5 - Отобразить список" << endl;
        cout << "6 - Сортировать список" << endl;
        cout << "7 - Удалить дубликаты" << endl;
        cout << "8 - Выйти" << endl;
        cout << "Выберите действие: ";
        cin >> choice;
        switch (choice) {
        case 1:
            cout << "Введите число: ";
            cin >> num;
            list.push_front(num);
            break;
        case 2:
            cout << "Введите число: ";
            cin >> num;
            list.push_back(num);
            break;
        case 3:
            list.pop_front();
            break;
        case 4:
            list.pop_back();
            break;
        case 5:
            list.display();
            break;
        case 6:
            list.sort();
            break;
        case 7:
            list.remove_duplicates();
            break;
        case 8:
            menu = false;
            break;
        default:
            cout << "Некорректное действие" << endl;
            break;
        }
    }
}