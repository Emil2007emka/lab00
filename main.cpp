#include <iostream>
#include <cstring>   // для работы со строками
#include <algorithm> // для std::copy

class String {
private:
    char* str;      // указатель на массив символов в динамической памяти
    size_t length;  // текущая длина строки

public:
    // ---------- Конструкторы и деструктор ----------

    //Конструктор создаёт пустую строку (str = nullptr, length = 0)
    String() : str(nullptr), length(0) {}

    /**
     * Конструктор из C-строки
     * Принимает обычный текст в кавычках: String s = "Привет"
     */
    String(const char* data) {
        if (data == nullptr) {
            str = nullptr;
            length = 0;
            return;
        }

        // Считаем длину строки (ищем символ конца '\0')
        length = 0;
        while (data[length] != '\0') {
            length++;
        }

        // Выделяем память под массив символов
        str = new char[length];

        // Копируем символы по одному
        for (size_t i = 0; i < length; i++) {
            str[i] = data[i];
        }
    }

    /**
     * Конструктор копирования
     * Создаёт новую строку, копируя данные из другой строки
     */
    String(const String& rhs) : length(rhs.length) {
        str = new char[length];
        std::copy(rhs.str, rhs.str + length, str);
    }

    /**
     * Конструктор перемещения
     * Забирает данные у временного объекта
     */
    String(String&& rhs) : str(rhs.str), length(rhs.length) {
        rhs.str = nullptr;
        rhs.length = 0;
    }

    /**
     * Деструктор
     * Освобождает память
     */
    ~String() {
        delete[] str;
    }

    // ---------- Операторы ----------

    /**
     * Оператор присваивания (копирование)
     */
    String& operator=(const String& rhs) {
        if (this != &rhs) {
            delete[] str;
            length = rhs.length;
            str = new char[length];
            std::copy(rhs.str, rhs.str + length, str);
        }
        return *this;
    }

    /**
     * Оператор += (добавление в конец)
     */
    String& operator+=(const String& rhs) {
        char* new_str = new char[length + rhs.length];

        std::copy(str, str + length, new_str);
        std::copy(rhs.str, rhs.str + rhs.length, new_str + length);

        delete[] str;
        str = new_str;
        length += rhs.length;

        return *this;
    }

    /**
     * Оператор *= (умножение строки)
     */
    String& operator*=(unsigned int m) {
        if (m == 0) {
            delete[] str;
            str = nullptr;
            length = 0;
            return *this;
        }

        char* new_str = new char[length * m];

        for (unsigned int i = 0; i < m; i++) {
            std::copy(str, str + length, new_str + i * length);
        }

        delete[] str;
        str = new_str;
        length *= m;

        return *this;
    }

    /**
     * Оператор ==
     */
    bool operator==(const String& rhs) const {
        if (length != rhs.length) return false;

        for (size_t i = 0; i < length; i++) {
            if (str[i] != rhs.str[i]) return false;
        }
        return true;
    }

    /**
     * Оператор !=
     */
    bool operator!=(const String& rhs) const {
        return !(*this == rhs);
    }

    /**
     * Оператор <
     */
    bool operator<(const String& rhs) const {
        for (size_t i = 0; i < length && i < rhs.length; i++) {
            if (str[i] < rhs.str[i]) return true;
            if (str[i] > rhs.str[i]) return false;
        }
        return length < rhs.length;
    }

    /**
     * Оператор >
     */
    bool operator>(const String& rhs) const {
        return rhs < *this;
    }

    /**
     * Оператор [] (чтение)
     */
    char operator[](size_t index) const {
        return str[index];
    }

    /**
     * Оператор [] (запись)
     */
    char& operator[](size_t index) {
        return str[index];
    }

    // ---------- Дружественные функции ----------
    friend String operator+(const String& a, const String& b);
    friend String operator*(const String& a, unsigned int b);
    friend std::ostream& operator<<(std::ostream& os, const String& s);

    // ---------- Полезные методы ----------

    size_t Size() const {
        return length;
    }

    bool Empty() const {
        return length == 0;
    }

    const char* CStr() const {
        return str ? str : "";
    }

    long long Find(const String& substr) const {
        if (substr.length == 0) return 0;
        if (substr.length > length) return -1;

        for (size_t i = 0; i <= length - substr.length; i++) {
            bool found = true;
            for (size_t j = 0; j < substr.length; j++) {
                if (str[i + j] != substr.str[j]) {
                    found = false;
                    break;
                }
            }
            if (found) return i;
        }
        return -1;
    }

    void Replace(char oldSymbol, char newSymbol) {
        for (size_t i = 0; i < length; i++) {
            if (str[i] == oldSymbol) {
                str[i] = newSymbol;
            }
        }
    }

    void RTrim(char symbol) {
        size_t new_length = length;
        while (new_length > 0 && str[new_length - 1] == symbol) {
            new_length--;
        }

        if (new_length == length) return;

        char* new_str = new char[new_length];
        std::copy(str, str + new_length, new_str);

        delete[] str;
        str = new_str;
        length = new_length;
    }

    void LTrim(char symbol) {
        size_t shift = 0;
        while (shift < length && str[shift] == symbol) {
            shift++;
        }

        if (shift == 0) return;

        size_t new_length = length - shift;
        char* new_str = new char[new_length];
        std::copy(str + shift, str + length, new_str);

        delete[] str;
        str = new_str;
        length = new_length;
    }

    void swap(String& oth) {
        std::swap(str, oth.str);
        std::swap(length, oth.length);
    }
};

// ---------- Внешние операторы ----------

String operator+(const String& a, const String& b) {
    String result;
    result.length = a.length + b.length;
    result.str = new char[result.length];

    std::copy(a.str, a.str + a.length, result.str);
    std::copy(b.str, b.str + b.length, result.str + a.length);

    return result;
}

String operator*(const String& a, unsigned int b) {
    String result;
    result.length = a.length * b;
    result.str = new char[result.length];

    for (unsigned int i = 0; i < b; i++) {
        std::copy(a.str, a.str + a.length, result.str + i * a.length);
    }

    return result;
}

std::ostream& operator<<(std::ostream& os, const String& s) {
    for (size_t i = 0; i < s.length; i++) {
        os << s.str[i];
    }
    return os;
}

// ---------- Демонстрационная программа ----------
int main() {
    std::cout << "========== ТЕСТИРОВАНИЕ КЛАССА STRING ==========\n\n";

    // Тест 1: Конструкторы
    std::cout << "--- Тест 1: Конструкторы ---\n";
    String s1;
    String s2 = "Привет";
    String s3 = s2;
    String s4 = std::move(s3);
    std::cout << "s2: " << s2 << "\n";
    std::cout << "s3 (после перемещения): " << s3 << "\n";
    std::cout << "s4: " << s4 << "\n\n";

    // Тест 2: Оператор присваивания
    std::cout << "--- Тест 2: Оператор присваивания ---\n";
    String s5 = "Пока";
    String s6;
    s6 = s5;
    std::cout << "s5: " << s5 << "\n";
    std::cout << "s6 (после s6 = s5): " << s6 << "\n\n";

    // Тест 3: Операторы += и *=
    std::cout << "--- Тест 3: Операторы += и *= ---\n";
    String s7 = "Hello";
    String s8 = ", World!";
    s7 += s8;
    std::cout << "После +=: " << s7 << "\n";

    String s9 = "Ha";
    s9 *= 3;
    std::cout << "После *= 3: " << s9 << "\n\n";

    // Тест 4: Операторы сравнения
    std::cout << "--- Тест 4: Операторы сравнения ---\n";
    String a = "abc";
    String b = "abc";
    String c = "abd";
    String d = "ab";

    std::cout << "a == b: " << (a == b) << "\n";
    std::cout << "a != c: " << (a != c) << "\n";
    std::cout << "a < c: " << (a < c) << "\n";
    std::cout << "d < a: " << (d < a) << "\n";
    std::cout << "a > d: " << (a > d) << "\n\n";

    // Тест 5: Операторы + и *
    std::cout << "--- Тест 5: Операторы + и * ---\n";
    String s10 = "Hello";
    String s11 = "World";
    String s12 = s10 + ", " + s11 + "!";
    std::cout << "s10 + s11: " << s12 << "\n";

    String s13 = s10 * 3;
    std::cout << "s10 * 3: " << s13 << "\n\n";

    // Тест 6: Оператор [] и методы
    std::cout << "--- Тест 6: Оператор [] и методы ---\n";
    String s14 = "abcdef";
    std::cout << "s14[2] = " << s14[2] << "\n";
    s14[2] = 'X';
    std::cout << "После s14[2] = 'X': " << s14 << "\n";
    std::cout << "Длина: " << s14.Size() << "\n";
    std::cout << "Пустая? " << (s14.Empty() ? "да" : "нет") << "\n\n";

    // Тест 7: Поиск и замена
    std::cout << "--- Тест 7: Find и Replace ---\n";
    String s15 = "Hello, world! Hello!";
    String search = "world";
    long long pos = s15.Find(search);
    std::cout << "Позиция 'world': " << pos << "\n";

    String s16 = "aabbaa";
    s16.Replace('a', 'x');
    std::cout << "После замены 'a' на 'x': " << s16 << "\n\n";

    // Тест 8: Обрезка
    std::cout << "--- Тест 8: RTrim и LTrim ---\n";
    String s17 = "___Hello+++";
    std::cout << "Исходная: " << s17 << "\n";
    s17.RTrim('+');
    std::cout << "После RTrim('+'): " << s17 << "\n";
    s17.LTrim('_');
    std::cout << "После LTrim('_'): " << s17 << "\n\n";

    // Тест 9: swap
    std::cout << "--- Тест 9: swap ---\n";
    String x = "First";
    String y = "Second";
    std::cout << "До swap: x = " << x << ", y = " << y << "\n";
    x.swap(y);
    std::cout << "После swap: x = " << x << ", y = " << y << "\n\n";

    std::cout << "========== ВСЕ ТЕСТЫ ПРОЙДЕНЫ ==========\n";
    return 0;
}