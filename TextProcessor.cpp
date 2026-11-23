#include "TextProcessor.h"

#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

std::string TextProcessor::process(const std::string& input) {
    const char* words[] = {"ноль", "один", "два", "три", "четыре",
                           "пять", "шесть", "семь", "восемь", "девять"};
    std::string result;
    bool newSentence = false;
    for (std::size_t i = 0; i < input.size(); ++i) {
        const unsigned char ch = static_cast<unsigned char>(input[i]);
        if (newSentence) {
            if (std::isspace(ch)) continue;
            if (!result.empty() && result.back() != '\n') result += '\n';
            newSentence = false;
        }
        if (ch >= '0' && ch <= '9') {
            // Разделяем соседние цифры словами с пробелами.
            if (i > 0 && input[i - 1] >= '0' && input[i - 1] <= '9') result += ' ';
            result += words[ch - '0'];
            if (i + 1 < input.size() && input[i + 1] >= '0' && input[i + 1] <= '9') {
                // Пробел добавится на следующей итерации.
            }
        } else {
            result += static_cast<char>(ch);
            if (ch == '.' || ch == '!' || ch == '?') {
                // Точка между цифрами — часть числа, не конец предложения.
                const bool decimalPoint = ch == '.' && i > 0 && i + 1 < input.size()
                    && std::isdigit(static_cast<unsigned char>(input[i - 1]))
                    && std::isdigit(static_cast<unsigned char>(input[i + 1]));
                if (!decimalPoint) newSentence = true;
            }
        }
    }
    return result;
}

void TextProcessor::processFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) throw std::runtime_error("Не удалось открыть файл: " + path);
    std::ostringstream content;
    content << file.rdbuf();
    if (file.bad()) throw std::runtime_error("Ошибка чтения файла: " + path);
    std::cout << "\nПреобразованный текст:\n" << process(content.str()) << "\n";
}
