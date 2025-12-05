#include "Publication.h"

Publication::Publication()
    : id(""), title(""), author(""), genre(""),
      pageCount(0), available(true) {}

Publication::Publication(const std::string &id,
                         const std::string &title,
                         const std::string &author,
                         const std::string &genre,
                         int pageCount,
                         bool available)
    : id(id),
      title(title),
      author(author),
      genre(genre),
      pageCount(pageCount),
      available(available) {}

const std::string &Publication::getId() const {
    return id;
}

const std::string &Publication::getTitle() const {
    return title;
}

const std::string &Publication::getAuthor() const {
    return author;
}

const std::string &Publication::getGenre() const {
    return genre;
}

int Publication::getPageCount() const {
    return pageCount;
}

bool Publication::isAvailable() const {
    return available;
}

void Publication::setId(const std::string &newId) {
    id = newId;
}

void Publication::setTitle(const std::string &newTitle) {
    title = newTitle;
}

void Publication::setAuthor(const std::string &newAuthor) {
    author = newAuthor;
}

void Publication::setGenre(const std::string &newGenre) {
    genre = newGenre;
}

void Publication::setPageCount(int pages) {
    pageCount = pages;
}

void Publication::setAvailable(bool isAvailable) {
    available = isAvailable;
}
