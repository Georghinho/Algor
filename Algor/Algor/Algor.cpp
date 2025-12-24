#include <iostream>
#include <set>
#include <vector>
#include <algorithm>
#include <chrono>
#include <fstream>
#include <random>
#include <string>
#include <cctype>
#include <limits>
#include <locale.h>

std::set<int> naiveSearch(const std::string& pattern, const std::string& text) {
    std::set<int> positions;
    int m = text.size();
    int n = pattern.size();

    if (n == 0 || n > m) return positions;

    for (int i = n - 1; i < m; i++) {
        int s = 0;

        while (s < n - 1 && pattern[s] == text[i - (n - 1 - s)]) {
            s++;
        }

        if (s == n - 1 && pattern[n - 1] == text[i]) {
            positions.insert(i - n + 1);
        }
    }

    return positions;
}

std::vector<int> computePrefixFunction(const std::string& pattern) {
    int m = pattern.size();
    std::vector<int> pi(m, 0);
    int j = 0;

    for (int i = 1; i < m; i++) {
        while (j > 0 && pattern[i] != pattern[j]) {
            j = pi[j - 1];
        }

        if (pattern[i] == pattern[j]) {
            j++;
        }

        pi[i] = j;
    }

    return pi;
}

std::vector<int> KMP(const std::string& text, const std::string& pattern) {
    std::vector<int> positions;
    int n = text.length();
    int m = pattern.length();

    if (m == 0 || n < m) return positions;

    std::vector<int> pi = computePrefixFunction(pattern);
    int j = 0;

    for (int i = 0; i < n; i++) {
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];
        }

        if (text[i] == pattern[j]) {
            j++;
        }

        if (j == m) {
            positions.push_back(i - m + 1);
            j = pi[j - 1];
        }
    }

    return positions;
}

std::string generateRandomString(int length, const std::string& alphabet) {
    std::string result;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, alphabet.size() - 1);

    result.reserve(length);
    for (int i = 0; i < length; i++) {
        result += alphabet[dis(gen)];
    }
    return result;
}

std::string generateRepeatedString(const std::string& base, int k) {
    std::string result;
    result.reserve(base.size() * k);

    for (int i = 0; i < k; i++) {
        result += base;
    }

    return result;
}

bool stringInAlphabet(const std::string& str, const std::string& alphabet) {
    for (char c : str) {
        if (alphabet.find(c) == std::string::npos) {
            return false;
        }
    }
    return true;
}

int inputInteger(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка! Введите целое число.\n";
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
    }
}

std::string chooseAlphabet() {
    std::cout << "\n=== ВЫБОР АЛФАВИТА ===\n";
    std::cout << "1. Использовать стандартный алфавит {a, b}\n";
    std::cout << "2. Ввести свой алфавит\n";
    std::cout << "3. Использовать первые N букв латинского алфавита\n";

    int choice = inputInteger("Ваш выбор: ");

    switch (choice) {
    case 1:
        return "ab";

    case 2: {
        std::string alphabet;
        std::cout << "Введите символы алфавита (без пробелов): ";
        std::getline(std::cin, alphabet);

        std::sort(alphabet.begin(), alphabet.end());
        alphabet.erase(std::unique(alphabet.begin(), alphabet.end()), alphabet.end());

        if (alphabet.empty()) {
            std::cout << "Алфавит не может быть пустым. Используем стандартный {a, b}.\n";
            return "ab";
        }

        std::cout << "Алфавит: " << alphabet << " (размер: " << alphabet.size() << ")\n";
        return alphabet;
    }

    case 3: {
        int n = inputInteger("Введите N (1-26): ");
        if (n < 1) n = 1;
        if (n > 26) n = 26;

        std::string alphabet;
        for (int i = 0; i < n; i++) {
            alphabet += char('a' + i);
        }

        std::cout << "Алфавит: " << alphabet << " (размер: " << alphabet.size() << ")\n";
        return alphabet;
    }

    default:
        std::cout << "Неверный выбор. Используем стандартный алфавит {a, b}.\n";
        return "ab";
    }
}

std::string inputString(const std::string& prompt, const std::string& alphabet) {
    std::cout << "\n=== " << prompt << " ===\n";
    std::cout << "1. Ввести строку вручную\n";
    std::cout << "2. Сгенерировать случайную строку\n";
    std::cout << "3. Создать строку вида (B)^k\n";

    int choice = inputInteger("Ваш выбор: ");

    switch (choice) {
    case 1: {
        std::string str;
        while (true) {
            std::cout << "Введите строку (только символы из алфавита): ";
            std::getline(std::cin, str);

            if (stringInAlphabet(str, alphabet)) {
                return str;
            }
            else {
                std::cout << "Ошибка! Строка содержит символы не из алфавита.\n";
                std::cout << "Алфавит: " << alphabet << "\n";
            }
        }
    }

    case 2: {
        int length = inputInteger("Введите длину строки: ");
        if (length < 0) {
            std::cout << "Длина не может быть отрицательной. Установлено: 0\n";
            length = 0;
        }

        std::string str = generateRandomString(length, alphabet);
        std::cout << "Сгенерирована строка длины " << length << "\n";
        if (length <= 100) {
            std::cout << "Строка: " << str << "\n";
        }
        else {
            std::cout << "Первые 100 символов: " << str.substr(0, 100) << "...\n";
        }
        return str;
    }

    case 3: {
        std::string base;
        while (true) {
            std::cout << "Введите базовую строку B: ";
            std::getline(std::cin, base);

            if (stringInAlphabet(base, alphabet)) {
                break;
            }
            else {
                std::cout << "Ошибка! Строка содержит символы не из алфавита.\n";
            }
        }

        int k = inputInteger("Введите количество повторений k: ");
        if (k < 0) {
            std::cout << "Количество повторений не может быть отрицательным. Установлено: 0\n";
            k = 0;
        }

        std::string str = generateRepeatedString(base, k);
        std::cout << "Создана строка длины " << str.size() << "\n";
        if (str.size() <= 100) {
            std::cout << "Строка: " << str << "\n";
        }
        else {
            std::cout << "Первые 100 символов: " << str.substr(0, 100) << "...\n";
        }
        return str;
    }

    default:
        std::cout << "Неверный выбор. Введите строку вручную.\n";
        std::string str;
        std::cout << "Введите строку: ";
        std::getline(std::cin, str);
        return str;
    }
}

int main() {
    setlocale(LC_ALL, "Rus");
    std::cout << "========================================\n";
    std::cout << "ПРОГРАММА СРАВНЕНИЯ АЛГОРИТМОВ ПОИСКА\n";
    std::cout << "========================================\n";

    std::string alphabet = chooseAlphabet();
    std::cout << "\nВыбранный алфавит: " << alphabet
        << " (размер: " << alphabet.size() << ")\n";

    std::string X = inputString("ЗАДАНИЕ СТРОКИ X (текст)", alphabet);
    std::string Y = inputString("ЗАДАНИЕ СТРОКИ Y (образец)", alphabet);

    std::cout << "\n========================================\n";
    std::cout << "ПАРАМЕТРЫ ЭКСПЕРИМЕНТА:\n";
    std::cout << "  Алфавит: " << alphabet << " (размер: " << alphabet.size() << ")\n";
    std::cout << "  Длина текста X: " << X.size() << "\n";
    if (X.size() <= 100) {
        std::cout << "  Текст X: " << X << "\n";
    }
    else {
        std::cout << "  Текст X (первые 100 символов): " << X.substr(0, 100) << "...\n";
    }
    std::cout << "  Длина образца Y: " << Y.size() << "\n";
    if (Y.size() <= 100) {
        std::cout << "  Образец Y: " << Y << "\n";
    }
    else {
        std::cout << "  Образец Y (первые 100 символов): " << Y.substr(0, 100) << "...\n";
    }
    std::cout << "========================================\n";

    if (X.empty() || Y.empty()) {
        std::cout << "\nОШИБКА: Текст или образец не могут быть пустыми!\n";
        return 1;
    }

    if (Y.size() > X.size()) {
        std::cout << "\nПРЕДУПРЕЖДЕНИЕ: Образец длиннее текста. Вхождений не будет.\n";
    }

    std::cout << "\nЗапуск наивного алгоритма...\n";
    auto start_naive = std::chrono::high_resolution_clock::now();
    std::set<int> naive_result = naiveSearch(Y, X);
    auto end_naive = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> time_naive = end_naive - start_naive;

    std::cout << "Запуск алгоритма Кнута-Морриса-Пратта...\n";
    auto start_kmp = std::chrono::high_resolution_clock::now();
    std::vector<int> kmp_result = KMP(X, Y);
    auto end_kmp = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> time_kmp = end_kmp - start_kmp;

    std::cout << "\n========================================\n";
    std::cout << "РЕЗУЛЬТАТЫ:\n";
    std::cout << "========================================\n";
    std::cout << "Наивный алгоритм:\n";
    std::cout << "  Время выполнения: " << time_naive.count() << " секунд\n";
    std::cout << "  Найдено вхождений: " << naive_result.size() << "\n";

    std::cout << "\nАлгоритм Кнута-Морриса-Пратта:\n";
    std::cout << "  Время выполнения: " << time_kmp.count() << " секунд\n";
    std::cout << "  Найдено вхождений: " << kmp_result.size() << "\n";

    if (naive_result.size() == kmp_result.size()) {
        std::cout << "\n✓ Результаты обоих алгоритмов совпадают!\n";
    }
    else {
        std::cout << "\nРезультаты не совпадают!\n";
        std::cout << "  Разница: " << std::abs((int)naive_result.size() - (int)kmp_result.size())
            << " вхождений\n";
    }

    if (!naive_result.empty() && naive_result.size() <= 20) {
        std::cout << "\nПозиции вхождений (индексация с 0):\n";
        std::cout << "  Наивный алгоритм: ";
        for (int pos : naive_result) std::cout << pos << " ";
        std::cout << "\n";

        std::cout << "  KMP: ";
        for (int pos : kmp_result) std::cout << pos << " ";
        std::cout << "\n";
    }
    else if (!naive_result.empty()) {
        std::cout << "\nНайдено " << naive_result.size() << " вхождений (слишком много для отображения)\n";

        int count = 0;
        for (int pos : naive_result) {
            if (count++ < 5) std::cout << pos << " ";
            else break;
        }
        if (naive_result.size() > 5) std::cout << "...";
        std::cout << "\n";
    }

    std::cout << "\n========================================\n";
    std::cout << "СРАВНЕНИЕ ПРОИЗВОДИТЕЛЬНОСТИ:\n";
    std::cout << "========================================\n";

    if (time_kmp.count() > 0) {
        double speedup = time_naive.count() / time_kmp.count();
        std::cout << "KMP быстрее наивного алгоритма в " << speedup << " раз\n";
    }

    
    if (time_naive.count() < time_kmp.count()) {
        std::cout << "Наивный алгоритм оказался быстрее KMP\n";
    }
    else {
        std::cout << "KMP оказался быстрее наивного алгоритма\n";
    }

    std::cout << "\n========================================\n";
    std::cout << "ЭКСПЕРИМЕНТ ЗАВЕРШЕН\n";
    std::cout << "========================================\n";

    return 0;
}