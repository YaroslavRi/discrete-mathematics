#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>    
#include <functional> 
using namespace std;

class Set
{
    vector<int> elements;

public:
    // Ручное заполнение множества
    void manualFill() {
        cout << "Ручное заполнение множества (10 элементов):" << endl;
        while (elements.size() < 10) {
            int value;
            cout << "Введите число для добавления в множество: ";
            cin >> value;
            add(value);
        }
    };

    // Случайное заполнение множества
    void randomFill(function<bool(int)> condition = nullptr) {
        cout << "Случайное заполнение множества:" << endl;
        while (elements.size() < 10) {
            int value = -50 + rand() % 101; // числа от -50 до 50

            if (condition == nullptr || condition(value)) {
                add(value);
            }
        }
    }

    // Заполнение по условию
    void fillByCondition() {
        int choice;
        cout << "Выберите условие для заполнения множества:" << endl
            << "1: Четные числа" << endl
            << "2: Нечетные числа" << endl
            << "3: Положительные числа (включая 0)" << endl
            << "4: Отрицательные числа" << endl
            << "5: Числа, кратные n" << endl;
        cin >> choice;

        switch (choice) {
        case 1:
            randomFill([](int x) { return x % 2 == 0; });
            break;
        case 2:
            randomFill([](int x) { return x % 2 != 0; });
            break;
        case 3:
            randomFill([](int x) { return x >= 0; });
            break;
        case 4:
            randomFill([](int x) { return x < 0; });
            break;
        case 5:
            int n;
            cout << "Введите число n: ";
            cin >> n;
            if (n != 0) {
                randomFill([n](int x) { return x % n == 0; });
            }
            else {
                cout << "Ошибка: n не может быть равно 0!" << endl;
            }
            break;
        default:
            cout << "Неверный выбор!" << endl;
            break;
        }
    };

    // Добавление элемента в множество
    void add(int value) {
        for (int element : elements) {
            if (value == element) {
                cout << "Элемент " << value << " уже существует в множестве!" << endl;
                return;
            }
        }
        elements.push_back(value);
        cout << "Добавлен элемент: " << value << endl;
        cout << "Текущее множество: ";
        print();
    }

    // Вывод множества
    void print() const {
        cout << "{ ";
        for (int i = 0; i < elements.size(); i++) {
            cout << elements[i];
            if (i < elements.size() - 1) cout << ", ";
        }
        cout << " }" << endl;
    }

    // Получение размера множества
    int size() const {
        return elements.size();
    }

    // Получение элемента по индексу
    int getElement(int index) const {
        if (index >= 0 && index < elements.size()) {
            return elements[index];
        }
        return 0;
    }

    // Проверка принадлежности элемента множеству
    bool contains(int value) const {
        for (int element : elements) {
            if (element == value) return true;
        }
        return false;
    }

    // Получение доступа к элементам (для операторов)
    const vector<int>& getElements() const {
        return elements;
    }

    // Дружественные функции для операций над множествами
    friend Set operator+(const Set&, const Set&); // Объединение
    friend Set operator^(const Set&, const Set&); // Пересечение
    friend Set operator/(const Set&, const Set&); // Разность
    friend Set operator%(const Set&, const Set&); // Симметрическая разность
    friend Set operator~(const Set&); // Дополнение
};

// Оператор объединения множеств
Set operator+(const Set& set1, const Set& set2) {
    Set result = set1;
    for (int item : set2.getElements()) {
        bool exists = false;
        for (int existing_item : set1.getElements()) {
            if (item == existing_item) {
                exists = true;
                break;
            }
        }
        if (!exists) {
            result.add(item);
        }
    }
    return result;
}

// Оператор пересечения множеств
Set operator^(const Set& set1, const Set& set2) {
    Set result;
    for (int item : set1.getElements()) {
        for (int existing_item : set2.getElements()) {
            if (item == existing_item) {
                result.add(item);
                break;
            }
        }
    }
    return result;
}

// Оператор разности множеств
Set operator/(const Set& set1, const Set& set2) {
    Set result;
    for (int item : set1.getElements()) {
        bool exists = false;
        for (int existing_item : set2.getElements()) {
            if (item == existing_item) {
                exists = true;
                break;
            }
        }
        if (!exists) {
            result.add(item);
        }
    }
    return result;
}

// Оператор симметрической разности множеств
Set operator%(const Set& set1, const Set& set2) {
    Set result;
    result = (set1 / set2) + (set2 / set1);
    return result;
}

// Оператор дополнения множества (универсум: числа от -50 до 50)
Set operator~(const Set& set) {
    Set complement;
    for (int i = -50; i <= 50; i++) {
        bool exists = false;
        for (int element : set.getElements()) {
            if (element == i) {
                exists = true;
                break;
            }
        }
        if (!exists) {
            complement.add(i);
        }
    }
    return complement;
}

int main() {
    srand(time(NULL));
    setlocale(LC_ALL, "Russian");

    cout << "=== РАБОТА С МНОЖЕСТВАМИ ===" << endl << endl;

    // Множество A1 - ручное заполнение
    Set A1;
    cout << "МНОЖЕСТВО A1:" << endl;
    A1.manualFill();
    cout << "Множество A1: ";
    A1.print();
    cout << endl;

    // Множество A2 - случайное заполнение
    Set A2;
    cout << "МНОЖЕСТВО A2:" << endl;
    A2.randomFill();
    cout << "Множество A2: ";
    A2.print();
    cout << endl;

    // Множество A3 - заполнение по условию
    Set A3;
    cout << "МНОЖЕСТВО A3:" << endl;
    A3.fillByCondition();
    cout << "Множество A3: ";
    A3.print();
    cout << endl;

    // Демонстрация операций над множествами
    cout << "=== ОПЕРАЦИИ НАД МНОЖЕСТВАМИ ===" << endl << endl;

    cout << "1. Объединение A2 + A3:" << endl;
    cout << "A2 + A3 = ";
    (A2 + A3).print();
    cout << endl;

    cout << "2. Пересечение A1 ^ A3:" << endl;
    cout << "A1 ^ A3 = ";
    (A1 ^ A3).print();
    cout << endl;

    cout << "3. Разность A3 / A1:" << endl;
    cout << "A3 / A1 = ";
    (A3 / A1).print();
    cout << endl;

    cout << "4. Симметрическая разность A3 % A1:" << endl;
    cout << "A3 % A1 = ";
    (A3 % A1).print();
    cout << endl;

    cout << "5. Дополнение ~A3:" << endl;
    cout << "~A3 = ";
    (~A3).print();
    cout << endl;

    cout << "6. Сложное выражение ((A1 + A2) / (A2 ^ A3)) % (~A3):" << endl;
    cout << "((A1 + A2) / (A2 ^ A3)) % (~A3) = ";
    (((A1 + A2) / (A2 ^ A3)) % (~A3)).print();
    cout << endl;

    // Дополнительная информация
    cout << "=== ИНФОРМАЦИЯ О МНОЖЕСТВАХ ===" << endl;
    cout << "Размер A1: " << A1.size() << " элементов" << endl;
    cout << "Размер A2: " << A2.size() << " элементов" << endl;
    cout << "Размер A3: " << A3.size() << " элементов" << endl;

    return 0;
}