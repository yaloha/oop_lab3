#include "../include/book.h"
#include <cstring>

Book::Book() : title(nullptr), year(0){}
Book::Book(const char *o_title, int32_t o_year) : year(validate_year(o_year)){
    if (o_title){
        title = new char[std::strlen(o_title) + 1];
        std::strcpy(title, o_title);
    } else {
        title = nullptr;
    }
}
Book::Book(int32_t o_year) : Book(nullptr, o_year){}
Book::Book(const char* o_title) : Book(o_title, 0){}
Book::~Book(){
    delete[] title;
}
Book::Book(const Book &other) : Book(other.title, other.year){}
Book::Book(Book &&other) noexcept {
    title = other.title;
    year = other.year;

    other.title = nullptr;
    other.year = 0;
}
Book& Book::operator=(Book other) noexcept {
    this->swap(other);
    return *this;
}

std::strong_ordering Book::operator<=>(const Book &other) const {
    const int cmp = cmp_title(title, other.title);

    if (cmp < 0)
        return std::strong_ordering::less;
    if (cmp > 0)
        return std::strong_ordering::greater;

    if (year < other.year)
        return std::strong_ordering::less;
    if (year > other.year)
        return std::strong_ordering::greater;

    return std::strong_ordering::equal;
}

bool Book::operator==(const Book &other) const {
    return cmp_title(title, other.title) == 0 && year == other.year;
}

std::ostream & operator<<(std::ostream &os, const Book& b) {
    os << "Title: " << (b.title ? b.title : "") << ", year: " << b.year;
    return os;
}
