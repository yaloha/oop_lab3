#pragma once
#include <compare>
#include <cstdint>
#include <stdexcept>

inline constexpr int32_t current_year = 2026;

class Book {
    char* title{nullptr};
    int32_t year{0};

    inline static int32_t validate_year(int32_t year){
        if (year > current_year){
            throw std::invalid_argument("year must be lower than current year");
        }
        return year;
    }

    inline void swap(Book& other) noexcept {
        std::swap(title, other.title);
        std::swap(year, other.year);
    }

public:

    Book();
    Book(const char* o_title, int32_t o_year);
    explicit Book(int32_t o_year);
    Book(const char* o_title);

    ~Book();
    Book(const Book& other);
    Book(Book&& other) noexcept;
    Book& operator=(Book other) noexcept;

    friend std::ostream& operator<<(std::ostream& os, const Book&);
    std::weak_ordering operator<=>(const Book& other) const;
    bool operator==(const Book& other) const;
};