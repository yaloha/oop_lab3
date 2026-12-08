#pragma once
#include <compare>
#include <iostream>
#include <cstring>
#include <stdexcept>
#include "book.h"

class BookSet {
    Book* data;
    size_t size_;
    size_t capacity;

private:
    inline void swap(BookSet& other) noexcept {
        std::swap(data, other.data);
        std::swap(size_, other.size_);
        std::swap(capacity, other.capacity);
    }

    size_t low_bound(const Book &book) const;

public:
    BookSet();
    ~BookSet();
    BookSet(Book *data, size_t size_, size_t capacity);
    BookSet(Book *data, size_t size_);
    explicit BookSet(size_t size_);

    BookSet(const BookSet &other);
    BookSet(BookSet &&other) noexcept;
    BookSet& operator=(BookSet other);

    bool contains(const Book& book) const;
    bool operator()(const Book& book) const;
    bool add(const Book& book);
    bool remove(const Book& book);

    BookSet& operator+=(const Book& book);
    BookSet& operator-=(const Book& book);

    BookSet operator|(const BookSet& other) const;   // объединение
    BookSet operator&(const BookSet& other) const;   // пересечение
    BookSet operator-(const BookSet& other) const;   // разность

    bool operator==(const BookSet& other) const;
    bool operator!=(const BookSet& other) const;

    const Book& operator[](size_t idx) const;

    friend std::ostream& operator<<(std::ostream& os, const BookSet& set);

    std::size_t size() const noexcept ;
    bool empty() const noexcept;

};