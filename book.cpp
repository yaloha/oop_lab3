#include "book.h"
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