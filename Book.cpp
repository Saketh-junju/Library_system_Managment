#include "Book.h"

Book::Book()
    : Publication(), isbn("") {}

Book::Book(const std::string &id,
           const std::string &title,
           const std::string &author,
           const std::string &genre,
           int pageCount,
           bool available,
           const std::string &isbn)
    : Publication(id, title, author, genre, pageCount, available),
      isbn(isbn) {}

const std::string &Book::getIsbn() const {
    return isbn;
}

void Book::setIsbn(const std::string &newIsbn) {
    isbn = newIsbn;
}

std::string Book::getType() const {
    return "Book";
}
