#include "../include/book.h"
#include <cstring>
#include <utility>

#include "../include/bookSet.h"

size_t BookSet::low_bound(const Book &book) const {
    int l = 0, r = size_;
    while (l < r) {
        size_t mid = l + (r - l) / 2;
        if (data[mid] < book)
            l = mid + 1;
        else
            r = mid;
    }
    return l;
}

BookSet::BookSet() : data(nullptr), size_(0), capacity(0) {}

BookSet::~BookSet() {
    delete[] data;
}

BookSet::BookSet(Book *data, size_t size_, size_t capacity) : data(data), size_(size_), capacity(capacity) {}

BookSet::BookSet(Book *data, size_t size_) : BookSet(data, size_, 2 * size_) {}

BookSet::BookSet(size_t size_) : BookSet(nullptr, size_, 2 * size_) {}

BookSet::BookSet(const BookSet &other) : BookSet(nullptr, other.size_, other.capacity) {
    if (capacity){
        data = new Book[capacity];
        for (size_t i = 0; i < size_; ++i) {
            data[i] = other.data[i];
        }
    }
}

BookSet::BookSet(BookSet &&other) noexcept : data(std::exchange(other.data, nullptr)), size_(std::exchange(other.size_, 0)), capacity(std::exchange(other.capacity, 0)) {}

BookSet& BookSet::operator=(BookSet other) {
    swap(other);
    return *this;
}

bool BookSet::contains(const Book &book) const {
    const size_t pos = low_bound(book);
    return pos < size_ && data[pos] == book;
}

bool BookSet::operator()(const Book &book) const {
    return contains(book);
}

bool BookSet::add(const Book &book) {
    const size_t idx = low_bound(book);
    if (idx < size_ && data[idx] == book) return false;
    
    if (size_ == capacity) {
        size_t new_capacity = capacity ? capacity * 2 : 1;
        Book* new_data = new Book[new_capacity];

        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = data[i];
        }

        delete[] data;
        data = new_data;
        capacity = new_capacity;
    }
    ++size_;
    for (size_t i = size_ - 1; i > idx; --i)
        data[i] = data[i - 1];
    data[idx] = book;
    return true;
}

bool BookSet::remove(const Book &book) {
    const size_t idx = low_bound(book);
    if (idx >= size_ || !(data[idx] == book)) return false;

    for (size_t i = idx; i + 1 < size_; ++i)
        data[i] = data[i + 1];
    --size_;
    return true;
}

std::size_t BookSet::size() const noexcept {
    return size_;
}

bool BookSet::empty() const noexcept {
    return size() == 0;
}

BookSet& BookSet::operator+=(const Book& book) {
    add(book);
    return *this;
}

BookSet& BookSet::operator-=(const Book& book) {
    remove(book);
    return *this;
}

bool BookSet::operator==(const BookSet& other) const {
    if (size_ != other.size_) return false;
    for (size_t i = 0; i < size_; ++i)
        if (data[i] != other.data[i]) return false;
    
    return true;
}

bool BookSet::operator!=(const BookSet& other) const {
    return !(*this == other);
}

const Book& BookSet::operator[](size_t idx) const {
    if (idx >= size_)
        throw std::out_of_range("index out of range");
    return data[idx];
}

std::ostream& operator<<(std::ostream& os, const BookSet& set) {
    os << "{ ";
    for (size_t i = 0; i < set.size_; ++i) {
        if (i != 0)
            os << ", ";
        os << set.data[i];
    }
    os << " }";
    return os;
}

BookSet BookSet::operator|(const BookSet& other) const {
    size_t newCap = other.size_ + size_;
    BookSet res(new Book[newCap], 0, newCap);
    size_t i = 0, j = 0, k = 0;
    while (i < size_ && j < other.size_) {
        if (data[i] < other.data[j])
            res.data[k++] = data[i++];
        else if (data[i] > other.data[j])
            res.data[k++] = other.data[j++];
        else {
            res.data[k++] = data[i++];
            j++;
        }
    }
    while (i < size_) res.data[k++] = data[i++];
    while (j < other.size_) res.data[k++] = other.data[j++];
    res.size_ = k;
    return res;
}

BookSet BookSet::operator&(const BookSet& other) const {
    size_t newCap = other.size_ > size_ ? size_ : other.size_;
    BookSet res(new Book[newCap], 0, newCap);
    size_t i = 0, j = 0, k = 0;
    while (i < size_ && j < other.size_) {
        if (data[i] < other.data[j]) ++i;
        else if (data[i] > other.data[j]) ++j;
        else {
            res.data[k++] = data[i++];
            j++;
        }
        ++res.size_;
    }
    res.size_ = k;
    return res;
}

BookSet BookSet::operator-(const BookSet& other) const {
    size_t newCap = size_;
    BookSet res(new Book[newCap], 0, newCap);
    size_t i = 0, j = 0, k = 0;
    while (i < size_ && j < other.size_) {
        if (data[i] < other.data[j]) res.data[k++] = data[i++];
        else if (data[i] > other.data[j]) ++j;
        else { ++i; ++j; }
    }
    while (i < size_) res.data[k++] = data[i++];
    res.size_ = k;
    return res;
}
