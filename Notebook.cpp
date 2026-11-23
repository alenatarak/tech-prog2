#include "Notebook.h"

#include <iostream>
#include <stdexcept>

Notebook::Notebook() : items_(nullptr), size_(0), capacity_(0) {
    std::cout << "[Notebook] Конструктор: создан справочник\n";
}

Notebook::~Notebook() {
    clear();
    delete[] items_;
    std::cout << "[Notebook] Деструктор: справочник уничтожен\n";
}

std::size_t Notebook::size() const { return size_; }

const NOTE& Notebook::at(std::size_t index) const {
    if (index >= size_) throw std::out_of_range("Запись с таким номером не существует.");
    return *items_[index];
}

void Notebook::ensureCapacity(std::size_t required) {
    if (required <= capacity_) return;
    const std::size_t newCapacity = capacity_ == 0 ? 2 : capacity_ * 2;
    NOTE** fresh = new NOTE*[newCapacity];
    for (std::size_t i = 0; i < size_; ++i) fresh[i] = items_[i];
    delete[] items_;
    items_ = fresh;
    capacity_ = newCapacity;
}

void Notebook::sortByPhonePrefix() {
    // Стабильная сортировка вставками по первым трем цифрам номера.
    for (std::size_t i = 1; i < size_; ++i) {
        NOTE* current = items_[i];
        const std::string prefix = current->getPhonePrefix();
        std::size_t j = i;
        while (j > 0 && items_[j - 1]->getPhonePrefix() > prefix) {
            items_[j] = items_[j - 1];
            --j;
        }
        items_[j] = current;
    }
}

void Notebook::add(std::size_t position, const NOTE& note) {
    if (position > size_) throw std::out_of_range("Позиция добавления вне диапазона.");
    NOTE* created = new NOTE(note);
    try {
        ensureCapacity(size_ + 1);
    } catch (...) {
        delete created;
        throw;
    }
    for (std::size_t i = size_; i > position; --i) items_[i] = items_[i - 1];
    items_[position] = created;
    ++size_;
    sortByPhonePrefix(); // после вставки на любую позицию восстанавливаем порядок
}

void Notebook::edit(std::size_t index, const NOTE& note) {
    if (index >= size_) throw std::out_of_range("Запись с таким номером не существует.");
    *items_[index] = note;
    sortByPhonePrefix();
}

void Notebook::remove(std::size_t index) {
    if (index >= size_) throw std::out_of_range("Запись с таким номером не существует.");
    delete items_[index];
    for (std::size_t i = index + 1; i < size_; ++i) items_[i - 1] = items_[i];
    --size_;
}

void Notebook::showAll() const {
    if (size_ == 0) {
        std::cout << "Справочник пуст.\n";
        return;
    }
    std::cout << "Записи отсортированы по первым трём цифрам телефона:\n";
    for (std::size_t i = 0; i < size_; ++i) {
        std::cout << i + 1 << ". " << *items_[i] << "\n";
    }
}

void Notebook::searchBySurname(const std::string& surname) const {
    bool found = false;
    for (std::size_t i = 0; i < size_; ++i) {
        if (items_[i]->getSurname() == surname) {
            std::cout << i + 1 << ". " << *items_[i] << "\n";
            found = true;
        }
    }
    if (!found) std::cout << "Люди с фамилией «" << surname << "» не найдены.\n";
}

void Notebook::clear() {
    for (std::size_t i = 0; i < size_; ++i) delete items_[i];
    size_ = 0;
}
