#ifndef NOTEBOOK_H
#define NOTEBOOK_H

#include "NOTE.h"
#include <cstddef>
#include <string>

class Notebook {
private:
    NOTE** items_; // динамический массив указателей; каждый NOTE также выделен динамически
    std::size_t size_;
    std::size_t capacity_;

    void ensureCapacity(std::size_t required);
    void sortByPhonePrefix();

public:
    Notebook();
    Notebook(const Notebook&) = delete;
    Notebook& operator=(const Notebook&) = delete;
    ~Notebook();

    std::size_t size() const;
    const NOTE& at(std::size_t index) const;
    void add(std::size_t position, const NOTE& note); // position: 0..size
    void edit(std::size_t index, const NOTE& note);
    void remove(std::size_t index);
    void showAll() const;
    void searchBySurname(const std::string& surname) const;
    void clear();
};

#endif
