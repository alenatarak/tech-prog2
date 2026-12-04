#include "NOTE.h"
#include "Notebook.h"
#include "TextProcessor.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
int readInt(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) throw std::runtime_error("Ввод завершён.");
    std::istringstream parser(line);
    int number;
    std::string extra;
    if (!(parser >> number) || (parser >> extra)) {
        throw std::invalid_argument("Введите целое число.");
    }
    return number;
}

std::size_t readPosition(const std::string& prompt, std::size_t min, std::size_t max) {
    const int value = readInt(prompt);
    if (value < 0 || static_cast<std::size_t>(value) < min ||
        static_cast<std::size_t>(value) > max) {
        throw std::out_of_range("Номер позиции вне допустимого диапазона.");
    }
    return static_cast<std::size_t>(value);
}

void showMenu() {
    std::cout << "\nменю\n"
              << "1. Добавить запись\n"
              << "2. Редактировать запись\n"
              << "3. Удалить запись\n"
              << "4. Показать все записи\n"
              << "5. Найти человека по фамилии\n"
              << "6. Прочитать и преобразовать текст из файла\n"
              << "7. Скопировать запись на выбранную позицию\n"
              << "8. Очистить справочник\n"
              << "0. Выход\n";
}
} // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    Notebook notebook;
    while (true) {
        showMenu();
        int command = -1;
        try {
            command = readInt("Выберите действие: ");
            switch (command) {
                case 0:
                    std::cout << "Завершение программы.\n";
                    return 0;
                case 1: {
                    const std::size_t pos = readPosition("Позиция новой записи (от 1 до количества+1): ",
                                                         1, notebook.size() + 1);
                    NOTE note;
                    if (!(std::cin >> note)) throw std::runtime_error("Ошибка ввода записи.");
                    notebook.add(pos - 1, note);
                    std::cout << "Запись добавлена и отсортирована по префиксу телефона.\n";
                    break;
                }
                case 2: {
                    const std::size_t pos = readPosition("Номер редактируемой записи: ", 1, notebook.size());
                    std::cout << "До изменения: " << notebook.at(pos - 1) << "\n";
                    NOTE note;
                    if (!(std::cin >> note)) throw std::runtime_error("Ошибка ввода записи.");
                    notebook.edit(pos - 1, note);
                    std::cout << "Запись изменена; сортировка обновлена.\n";
                    break;
                }
                case 3: {
                    const std::size_t pos = readPosition("Номер удаляемой записи: ", 1, notebook.size());
                    notebook.remove(pos - 1);
                    std::cout << "Запись удалена.\n";
                    break;
                }
                case 4:
                    notebook.showAll();
                    break;
                case 5: {
                    std::cout << "Введите фамилию: ";
                    std::string surname;
                    if (!std::getline(std::cin, surname)) throw std::runtime_error("Ошибка ввода.");
                    notebook.searchBySurname(surname);
                    break;
                }
                case 6: {
                    std::cout << "Путь к текстовому файлу: ";
                    std::string path;
                    if (!std::getline(std::cin, path)) throw std::runtime_error("Ошибка ввода.");
                    TextProcessor::processFile(path);
                    break;
                }
                case 7: {
                    const std::size_t source = readPosition("Номер копируемой записи: ", 1, notebook.size());
                    const std::size_t target = readPosition("Позиция копии (от 1 до количества+1): ",
                                                            1, notebook.size() + 1);
                    notebook.add(target - 1, notebook.at(source - 1));
                    std::cout << "Копия добавлена; записи отсортированы.\n";
                    break;
                }
                case 8:
                    notebook.clear();
                    std::cout << "Все записи удалены.\n";
                    break;
                default:
                    std::cout << "Неизвестная команда.\n";
                    break;
            }
        } catch (const std::exception& error) {
            std::cerr << "Ошибка: " << error.what() << "\n";
            if (!std::cin) break;
        }
    }
    return 0;
}
