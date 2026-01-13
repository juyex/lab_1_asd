#include <iostream>
#include <vector>
#include <random>
#include <algorithm>

template<typename T>
struct Node {
    T data;
    Node<T>* prev;
    Node<T>* next;

    Node(const T& val) : data(val), prev(nullptr), next(nullptr) {}
};

// Шаблонный двусвязный список
template<typename T>
class DoubleLinkedList {
private:
    Node<T>* head;
    Node<T>* tail;

    bool contains(const T& value) const {
        Node<T>* curr = head;
        while (curr != nullptr) {
            if (curr->data == value) {
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

public:
    DoubleLinkedList() : head(nullptr), tail(nullptr) {}

    DoubleLinkedList(const std::vector<T>& values) : head(nullptr), tail(nullptr) {
        for (const T& val : values) {
            addElementSilent(val);
        }
    }

    DoubleLinkedList(const DoubleLinkedList& other) : head(nullptr), tail(nullptr) {
        Node<T>* curr = other.head;
        while (curr != nullptr) {
            addElementSilent(curr->data);
            curr = curr->next;
        }
    }

    DoubleLinkedList& operator=(const DoubleLinkedList& other) {
        if (this != &other) {
            clear();
            Node<T>* curr = other.head;
            while (curr != nullptr) {
                addElementSilent(curr->data);
                curr = curr->next;
            }
        }
        return *this;
    }

    ~DoubleLinkedList() {
        clear();
    }

    // Добавление элемента в конец
    bool addElementSilent(const T& value) {
        if (contains(value)) {
            return false;
        }
        Node<T>* newNode = new Node<T>(value);
        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        return true;
    }

    // Добавление элемента в конец
    bool addElement(const T& value) {
        if (contains(value)) {
            std::cout << "Element " << value << " already exists in the list.\n";
            return false;
        }
        Node<T>* newNode = new Node<T>(value);
        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        return true;
    }

    // Добавление в начало
    bool addToFront(const T& value) {
        if (contains(value)) {
            std::cout << "Element " << value << " already exists in the list.\n";
            return false;
        }

        Node<T>* newNode = new Node<T>(value);
        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        return true;
    }

    // Добавление после определенного элемента
    bool addAfter(const T& afterValue, const T& newValue) {
        if (contains(newValue)) {
            std::cout << "Element " << newValue << " already exists in the list.\n";
            return false;
        }
        if (head == nullptr) {
            std::cout << "Sequence is empty.\n";
            return false;
        }
        Node<T>* curr = head;
        while (curr != nullptr && curr->data != afterValue) {
            curr = curr->next;
        }
        if (curr == nullptr) {
            std::cout << "Element " << afterValue << " not found.\n";
            return false;
        }
        Node<T>* newNode = new Node<T>(newValue);
        newNode->next = curr->next;
        newNode->prev = curr;
        if (curr->next != nullptr) {
            curr->next->prev = newNode;
        }
        else {
            tail = newNode;
        }
        curr->next = newNode;
        return true;
    }

    // Удаление с начала
    bool removeFront() {
        if (head == nullptr) {
            std::cout << "Sequence is empty.\n";
            return false;
        }
        Node<T>* temp = head;
        head = head->next;
        if (head != nullptr) {
            head->prev = nullptr;
        }
        else {
            tail = nullptr;
        }
        delete temp;
        return true;
    }

    // Удаление с конца
    bool removeBack() {
        if (tail == nullptr) {
            std::cout << "Sequence is empty.\n";
            return false;
        }
        Node<T>* temp = tail;
        if (tail->prev != nullptr) {
            tail = tail->prev;
            tail->next = nullptr;
        }
        else {
            head = tail = nullptr;
        }
        delete temp;
        return true;
    }

    // Удаление элемента по значению
    bool removeElement(const T& value) {
        if (head == nullptr) {
            std::cout << "Sequence is empty.\n";
            return false;
        }
        Node<T>* curr = head;
        while (curr != nullptr && curr->data != value) {
            curr = curr->next;
        }
        if (curr == nullptr) {
            std::cout << "Element " << value << " not found.\n";
            return false;
        }
        if (curr->prev != nullptr) {
            curr->prev->next = curr->next;
        }
        else {
            head = curr->next;
        }
        if (curr->next != nullptr) {
            curr->next->prev = curr->prev;
        }
        else {
            tail = curr->prev;
        }
        delete curr;
        return true;
    }

    // Получение элементов в диапазоне
    std::vector<T> getElementsInRange(const T& f, const T& k) const {
        std::vector<T> result;
        Node<T>* curr = head;
        while (curr != nullptr) {
            if (curr->data >= f && curr->data <= k) {
                result.push_back(curr->data);
            }
            curr = curr->next;
        }
        return result;
    }

    // Создание нового списка из элементов в диапазоне
    DoubleLinkedList<T> createRangeList(const T& f, const T& k) const {
        std::vector<T> rangeElements = getElementsInRange(f, k);
        return DoubleLinkedList<T>(rangeElements);
    }

    // Заполнение случайными числами
    bool fillRandom(int count, const T& minVal, const T& maxVal) {
        clear();
        if constexpr (std::is_integral_v<T>) {
            long long possibleValues = static_cast<long long>(maxVal) - static_cast<long long>(minVal) + 1;
            if (count > possibleValues) {
                std::cout << "Cannot generate " << count
                    << " unique integers in range [" << minVal << ", " << maxVal << "]\n";
                return false;
            }
        }
        if constexpr (!std::is_integral_v<T>) {
            if (count > 1000) {
                std::cout << "Warning: Generating " << count
                    << " unique real numbers may take a long time.\n";
            }
        }
        std::random_device rd;
        std::mt19937 gen(rd());
        int attempts = 0;
        const int MAX_ATTEMPTS = count * 10;
        if constexpr (std::is_integral_v<T>) {
            std::uniform_int_distribution<T> dist(minVal, maxVal);
            for (int i = 0; i < count; i++) {
                T value;
                int elementAttempts = 0;
                do {
                    value = dist(gen);
                    attempts++;
                    elementAttempts++;
                    if (attempts > MAX_ATTEMPTS || elementAttempts > 100) {
                        std::cout << "Error: Failed to generate " << count
                            << " unique numbers. Only " << i
                            << " numbers were generated.\n";
                        clear();
                        return false;
                    }
                } while (contains(value));
                addElementSilent(value);
            }
        }
        else {
            std::uniform_real_distribution<T> dist(minVal, maxVal);
            for (int i = 0; i < count; i++) {
                T value;
                int elementAttempts = 0;
                do {
                    value = dist(gen);
                    attempts++;
                    elementAttempts++;

                    if (attempts > MAX_ATTEMPTS || elementAttempts > 100) {
                        std::cout << "Error: Failed to generate " << count
                            << " unique numbers. Only " << i
                            << " numbers were generated.\n";
                        clear();
                        return false;
                    }
                } while (contains(value));
                addElementSilent(value);
            }
        }
        return true;
    }

    // Вывод списка
    void print(const std::string& name = "") const {
        if (head == nullptr) {
            if (!name.empty()) {
                std::cout << name << ": ";
            }
            std::cout << "Sequence is empty\n";
            return;
        }
        if (!name.empty()) {
            std::cout << name << ": ";
        }
        Node<T>* curr = head;
        while (curr != nullptr) {
            std::cout << curr->data;
            if (curr->next != nullptr) {
                std::cout << ", ";
            }
            curr = curr->next;
        }
        std::cout << std::endl;
    }

    void clear() {
        Node<T>* curr = head;
        while (curr != nullptr) {
            Node<T>* next = curr->next;
            delete curr;
            curr = next;
        }
        head = tail = nullptr;
    }

    bool isEmpty() const {
        return head == nullptr;
    }
};

// Функция обработки списка для конкретного типа
template<typename T>
void processList() {
    DoubleLinkedList<T> original_list;
    DoubleLinkedList<T> result_list;
    bool is_original_created = false;
    int choice;
    T data, elem, f, k;
    while (true) {
        std::cout << "\n====== MAIN MENU ======\n";
        if (!is_original_created) {
            std::cout << "1) Create original sequence manually\n";
            std::cout << "2) Create original sequence randomly\n";
            std::cout << "0) Exit\n";
            std::cout << "Your choice: ";
        }
        else {
            std::cout << "1) Get sequence from range [f;k]\n";
            std::cout << "2) Add element to original sequence\n";
            std::cout << "3) Remove element from original sequence\n";
            std::cout << "4) Display original and result sequences\n";
            std::cout << "0) Exit\n";
            std::cout << "Your choice: ";
        }
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input. Try again.\n";
            continue;
        }
        if (!is_original_created) {
            switch (choice) {
            case 1: {
                original_list.clear();
                result_list.clear();
                int count;
                std::cout << "How many elements to add? ";
                std::cin >> count;
                for (int i = 0; i < count; i++) {
                    std::cout << "Element " << i + 1 << ": ";
                    std::cin >> data;
                    while (!original_list.addElementSilent(data)) {
                        std::cout << "Element already exists. Enter another value: ";
                        std::cin >> data;
                    }
                }
                is_original_created = true;
                std::cout << "Original sequence created successfully.\n";
                break;
            }
            case 2: {
                int count;
                T minVal, maxVal;
                std::cout << "Number of elements: ";
                std::cin >> count;
                std::cout << "Minimum value: ";
                std::cin >> minVal;
                std::cout << "Maximum value: ";
                std::cin >> maxVal;
                original_list.clear();
                result_list.clear();
                bool success = original_list.fillRandom(count, minVal, maxVal);
                if (success) {
                    is_original_created = true;
                    std::cout << "Original sequence created successfully.\n";
                }
                break;
            }
            case 0:
                std::cout << "Exiting program.\n";
                return;

            default:
                std::cout << "Invalid choice. Please create a sequence first.\n";
            }
        }
        else {
            switch (choice) {
            case 1: {
                if (original_list.isEmpty()) {
                    std::cout << "Original sequence is empty.\n";
                    break;
                }
                std::cout << "Enter range start (f): ";
                std::cin >> f;
                std::cout << "Enter range end (k): ";
                std::cin >> k;
                if (f > k) {
                    std::cout << "Error: range start is greater than range end.\n";
                    break;
                }
                result_list = original_list.createRangeList(f, k);
                std::cout << "Result sequence (numbers from range ["
                    << f << ", " << k << "]) created successfully.\n";
                break;
            }
            case 2: {
                std::cout << "1) Add element to beginning\n";
                std::cout << "2) Add element to end\n";
                std::cout << "3) Add element after specific element\n";
                int subChoice;
                while (true) {
                    std::cout << "Your choice: ";
                    std::cin >> subChoice;
                    if (subChoice >= 1 && subChoice <= 3) {
                        break;
                    }
                    std::cout << "Invalid choice. Please enter 1, 2 or 3.\n";
                }
                bool success = false;
                do {
                    std::cout << "Enter value: ";
                    std::cin >> data;

                    switch (subChoice) {
                    case 1:
                        success = original_list.addToFront(data);
                        if (success) {
                            std::cout << "Element added to beginning.\n";
                        }
                        break;
                    case 2:
                        success = original_list.addElement(data);
                        if (success) {
                            std::cout << "Element added to end.\n";
                        }
                        break;
                    case 3:
                        std::cout << "After which element to add? ";
                        std::cin >> elem;
                        success = original_list.addAfter(elem, data);
                        if (success) {
                            std::cout << "Element added.\n";
                        }
                        break;
                    }
                } while (!success);
                break;
            }
            case 3: {
                if (original_list.isEmpty()) {
                    std::cout << "Original sequence is empty.\n";
                    break;
                }
                std::cout << "1) Remove element from beginning\n";
                std::cout << "2) Remove element from end\n";
                std::cout << "3) Remove specific element\n";

                int subChoice;
                while (true) {
                    std::cout << "Your choice: ";
                    std::cin >> subChoice;
                    if (subChoice >= 1 && subChoice <= 3) {
                        break;
                    }
                    std::cout << "Invalid choice. Please enter 1, 2 or 3.\n";
                }
                bool success = false;
                switch (subChoice) {
                case 1:
                    success = original_list.removeFront();
                    if (success) {
                        std::cout << "First element removed.\n";
                    }
                    break;
                case 2:
                    success = original_list.removeBack();
                    if (success) {
                        std::cout << "Last element removed.\n";
                    }
                    break;
                case 3:
                    do {
                        std::cout << "Enter element value to remove: ";
                        std::cin >> data;
                        success = original_list.removeElement(data);
                        if (success) {
                            std::cout << "Element removed.\n";
                        }
                    } while (!success);
                    break;
                }
                break;
            }
            case 4: {
                std::cout << "\n=== DISPLAY SEQUENCES ===\n";
                std::cout << "ORIGINAL SEQUENCE (all numbers):\n";
                original_list.print();
                std::cout << "\nRESULT SEQUENCE (numbers from range):\n";
                result_list.print();
                break;
            }
            case 0:
                std::cout << "Exiting program.\n";
                return;

            default:
                std::cout << "Invalid choice. Try again.\n";
            }
        }
    }
}

int main() {
    std::cout << "=== SEQUENCE PROCESSING PROGRAM ===\n";
    std::cout << "Program creates original sequence of unique numbers.\n";
    std::cout << "Then finds numbers from original sequence that fall into specified range [f;k].\n";
    std::cout << "\nChoose data type:\n";
    std::cout << "1) int (integers)\n";
    std::cout << "2) double (real numbers)\n";
    std::cout << "3) float (single precision real numbers)\n";
    std::cout << "Your choice: ";
    int typeChoice;
    std::cin >> typeChoice;
    if (typeChoice == 1) {
        processList<int>();
    }
    else if (typeChoice == 2) {
        processList<double>();
    }
    else if (typeChoice == 3) {
        processList<float>();
    }
    else {
        std::cout << "Invalid choice. Using int by default.\n";
        processList<int>();
    }
    return 0;
}