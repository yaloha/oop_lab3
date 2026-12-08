#include "book.h"
#include "bookSet.h"

#include <iostream>

int main() {
    BookSet set;

    set.add(Book("meow", 2011));
    set.add(Book("A", 2000));
    set.add(Book("meow", 2011));

    std::cout << "size: " << set.size() << std::endl;
    std::cout << "set: " << set << std::endl;

    std::cout << "contains meow: " << set.contains(Book("meow", 2011)) << std::endl;

    set.remove(Book("A", 2000));
    std::cout << "after remove: " << set << std::endl;

    BookSet other;
    other.add(Book("meow", 2011));
    other.add(Book("something", 1940));

    std::cout << "| :" << (set | other) << std::endl;
    std::cout << "& :" << (set & other) << std::endl;
    std::cout << "- :" << (set - other) << std::endl;

    std::cout << " == : " << (set == other) << std::endl;

    set += Book("A", 2000);
    std::cout << "after +=: " << set << std::endl;

    return 0;
}