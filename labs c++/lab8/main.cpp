#include "mdict.hpp"
#include <iostream>
#include <limits>
#include <string>

static bool arg_is_i(const char* s) {
    return s && s[0] == 'i' && s[1] == '\0';
}

static void flush_bad_input() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int menu() {
    std::cout
        << "\n========== МЕНЮ ==========\n"
        << "1) Добавить слово в словарь\n"
        << "2) Удалить слово по английскому значению\n"
        << "3) Перевести слово с английского на русский (двоичный поиск)\n"
        << "4) Перевести слово с русского на английский (перебор)\n"
        << "5) Просмотреть словарь\n"
        << "6) Записать словарь в файл\n"
        << "7) Выход\n"
        << "Выберите пункт меню (1–7): ";

    int x;
    if (!(std::cin >> x)) {
        flush_bad_input();
        return -1;
    }
    return x;
}

static void interactive() {
    Dictionary* dict = nullptr;
    int n = 0, cap = 0;
    dict_init(dict, n, cap);

    std::cout << "Интерактивный режим.\n";
    std::cout << "ВНИМАНИЕ: русские слова вводите латиницей (пример: kot, sobaka).\n";

    while (true) {
        int choice = menu();

        if (choice < 1 || choice > 7) {
            std::cout << "Ошибка: нужно ввести число от 1 до 7.\n";
            continue;
        }

        if (choice == 7) {
            std::cout << "Выход из программы.\n";
            break;
        }

        if (choice == 1) {
            std::cout << "Введите английское слово: ";
            std::string en;
            std::cin >> en;

            std::cout << "Введите русский перевод (латиницей): ";
            std::string ru;
            std::cin >> ru;

            dict_add(dict, n, cap, en.c_str(), ru.c_str());
            std::cout << "Запись успешно добавлена или обновлена.\n";
        }
        else if (choice == 2) {
            std::cout << "Введите английское слово для удаления: ";
            std::string en;
            std::cin >> en;

            if (dict_remove_by_engl(dict, n, en.c_str()))
                std::cout << "Запись успешно удалена.\n";
            else
                std::cout << "Слово не найдено в словаре.\n";
        }
        else if (choice == 3) {
            std::cout << "Введите английское слово: ";
            std::string en;
            std::cin >> en;

            const char* ru = dict_translate_en_ru(dict, n, en.c_str());
            if (ru)
                std::cout << "Перевод: " << en << " → " << ru << "\n";
            else
                std::cout << "Слово не найдено.\n";
        }
        else if (choice == 4) {
            std::cout << "Введите русское слово (латиницей): ";
            std::string ru;
            std::cin >> ru;

            const char* en = dict_translate_ru_en(dict, n, ru.c_str());
            if (en)
                std::cout << "Перевод: " << ru << " → " << en << "\n";
            else
                std::cout << "Слово не найдено.\n";
        }
        else if (choice == 5) {
            dict_print(dict, n);
        }
        else if (choice == 6) {
            std::cout << "Введите имя файла (например: dictionary.bin): ";
            std::string fn;
            std::cin >> fn;

            if (dict_save_to_file(dict, n, fn.c_str()))
                std::cout << "Словарь успешно записан в файл: " << fn << "\n";
            else
                std::cout << "Ошибка записи в файл.\n";
        }
    }

    dict_free(dict, n, cap);
}

static void demo() {
    std::cout << "=============================================\n";
    std::cout << "ДЕМОНСТРАЦИОННЫЙ РЕЖИМ РАБОТЫ ПРОГРАММЫ\n";
    std::cout << "=============================================\n\n";
    std::cout << "ВНИМАНИЕ: русские слова записаны латиницей (kot, sobaka и т.п.).\n\n";

    Dictionary* dict = nullptr;
    int n = 0, cap = 0;

    std::cout << "1) Формирование словаря из 10 начальных слов.\n";
    dict_init(dict, n, cap);
    dict_print(dict, n);

    std::cout << "\n2) Перевод EN → RU.\n";
    std::cout << "   Используется двоичный поиск в отсортированном массиве.\n";
    const char* ru = dict_translate_en_ru(dict, n, "cat");
    std::cout << "   cat → " << (ru ? ru : "не найдено") << "\n";

    std::cout << "\n3) Перевод RU → EN.\n";
    std::cout << "   Используется метод перебора (линейный поиск).\n";
    const char* en = dict_translate_ru_en(dict, n, "sobaka");
    std::cout << "   sobaka → " << (en ? en : "не найдено") << "\n";

    std::cout << "\n4) Добавление слов в словарь с сохранением сортировки по английскому слову.\n";
    dict_add(dict, n, cap, "computer", "kompyuter");
    dict_add(dict, n, cap, "blue", "siniy");
    std::cout << "   Добавлены: computer—kompyuter, blue—siniy\n";
    dict_print(dict, n);

    std::cout << "\n5) Обновление существующего слова (без дублирования).\n";
    dict_add(dict, n, cap, "dog", "pes");
    std::cout << "   Обновлено: dog → pes\n";
    dict_print(dict, n);

    std::cout << "\n6) Удаление слова по английскому значению.\n";
    std::cout << "   Используется двоичный поиск.\n";
    bool removed = dict_remove_by_engl(dict, n, "milk");
    std::cout << "   milk удалено? " << (removed ? "да" : "нет") << "\n";
    dict_print(dict, n);

    std::cout << "\n7) Запись словаря в файл (отсортирован по EN).\n";
    const char* filename = "dictionary_output.bin";
    bool saved = dict_save_to_file(dict, n, filename);
    std::cout << "   Запись в файл '" << filename << "': " << (saved ? "успешно" : "ошибка") << "\n";

    std::cout << "\n8) Освобождение динамической памяти.\n";
    dict_free(dict, n, cap);

    std::cout << "\nДемонстрация завершена.\n";
}

int main(int argc, char* argv[]) {
    bool isInteractive = false; 

    if (argc == 2 && arg_is_i(argv[1])) {
        isInteractive = true;
    }

    if (isInteractive) {
        interactive();
    } else {
        demo();
    }
    return 0;
}
