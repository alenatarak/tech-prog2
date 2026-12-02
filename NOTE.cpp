#include "NOTE.h"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
std::string validateName(const std::string& name) {
    if (name.empty() || name.find_first_not_of(" \t") == std::string::npos) {
        throw std::invalid_argument("Фамилия и имя не могут быть пустыми.");
    }
    return name;
}

bool leapYear(int year) {
    return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
}

void validateBirthday(int day, int month, int year) {
    if (year < 1 || year > 9999 || month < 1 || month > 12) {
        throw std::invalid_argument("Некорректная дата рождения.");
    }
    const int days[] = {31, leapYear(year) ? 29 : 28, 31, 30, 31, 30,
                        31, 31, 30, 31, 30, 31};
    if (day < 1 || day > days[month - 1]) {
        throw std::invalid_argument("Некорректная дата рождения.");
    }
}

std::string digitsOnly(const std::string& value) {
    std::string digits;
    for (unsigned char ch : value) {
        if (std::isdigit(ch)) {
            digits += static_cast<char>(ch);
        } else if (ch != '+' && ch != '-' && ch != '(' && ch != ')' && ch != ' ') {
            throw std::invalid_argument("Номер телефона содержит недопустимые символы.");
        }
    }
    if (digits.size() < 3 || digits.size() > 15) {
        throw std::invalid_argument("Номер телефона должен содержать от 3 до 15 цифр.");
    }
    return digits;
}
} // namespace

NOTE::NOTE() : surname_(""), firstName_(""), phone_(""), birthday_{1, 1, 2000} {
    std::cout << "[NOTE] Конструктор без параметров\n";
}

NOTE::NOTE(const std::string& surname, const std::string& firstName,
           const std::string& phone, int day, int month, int year)
    : NOTE() {
    setSurname(surname);
    setFirstName(firstName);
    setPhone(phone);
    setBirthday(day, month, year);
    std::cout << "[NOTE] Конструктор с параметрами: " << surname_ << "\n";
}

NOTE::NOTE(const NOTE& other)
    : surname_(other.surname_), firstName_(other.firstName_), phone_(other.phone_),
      birthday_{other.birthday_[0], other.birthday_[1], other.birthday_[2]} {
    std::cout << "[NOTE] Конструктор копирования: " << surname_ << "\n";
}

NOTE& NOTE::operator=(const NOTE& other) {
    if (this != &other) {
        surname_ = other.surname_;
        firstName_ = other.firstName_;
        phone_ = other.phone_;
        for (int i = 0; i < 3; ++i) birthday_[i] = other.birthday_[i];
    }
    return *this;
}

NOTE::~NOTE() {
    std::cout << "[NOTE] Деструктор: " << (surname_.empty() ? "(пустая запись)" : surname_) << "\n";
}

const std::string& NOTE::getSurname() const { return surname_; }
const std::string& NOTE::getFirstName() const { return firstName_; }
const std::string& NOTE::getPhone() const { return phone_; }
int NOTE::getDay() const { return birthday_[0]; }
int NOTE::getMonth() const { return birthday_[1]; }
int NOTE::getYear() const { return birthday_[2]; }

std::string NOTE::getPhonePrefix() const {
    return digitsOnly(phone_).substr(0, 3);
}

void NOTE::setSurname(const std::string& surname) { surname_ = validateName(surname); }
void NOTE::setFirstName(const std::string& firstName) { firstName_ = validateName(firstName); }
void NOTE::setPhone(const std::string& phone) {
    digitsOnly(phone);
    phone_ = phone;
}
void NOTE::setBirthday(int day, int month, int year) {
    validateBirthday(day, month, year);
    birthday_[0] = day;
    birthday_[1] = month;
    birthday_[2] = year;
}

std::istream& operator>>(std::istream& in, NOTE& note) {
    std::string surname, firstName, phone, date;
    std::cout << "Фамилия: ";
    if (!std::getline(in, surname)) return in;
    std::cout << "Имя: ";
    if (!std::getline(in, firstName)) return in;
    std::cout << "Телефон: ";
    if (!std::getline(in, phone)) return in;
    std::cout << "Дата рождения (день месяц год): ";
    if (!std::getline(in, date)) return in;

    std::istringstream parser(date);
    int day, month, year;
    std::string extra;
    if (!(parser >> day >> month >> year) || (parser >> extra)) {
        throw std::invalid_argument("Введите дату тремя целыми числами: Д М Г.");
    }

    // Проверяем и записываем данные сначала во временный объект,
    // чтобы при ошибке прежняя запись не изменилась.
    NOTE temp(surname, firstName, phone, day, month, year);
    note = temp;
    return in;
}

std::ostream& operator<<(std::ostream& out, const NOTE& note) {
    const char oldFill = out.fill('0');
    out << note.surname_ << " " << note.firstName_
        << " | телефон: " << note.phone_
        << " | дата рождения: "
        << std::setw(2) << note.birthday_[0] << "."
        << std::setw(2) << note.birthday_[1] << "."
        << std::setw(4) << note.birthday_[2];
    out.fill(oldFill);
    return out;
}
