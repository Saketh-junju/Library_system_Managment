#include "Journal.h"

Journal::Journal()
    : Publication(), volume(0) {}

Journal::Journal(const std::string &id,
                 const std::string &title,
                 const std::string &author,
                 const std::string &genre,
                 int pageCount,
                 int volume,
                 bool available)
    : Publication(id, title, author, genre, pageCount, available),
      volume(volume) {}

int Journal::getVolume() const {
    return volume;
}

void Journal::setVolume(int v) {
    volume = v;
}

std::string Journal::getType() const {
    return "Journal";
}
