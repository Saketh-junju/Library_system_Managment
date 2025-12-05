#include "Magazine.h"

Magazine::Magazine()
    : Publication(), issueNumber(0) {}

Magazine::Magazine(const std::string &id,
                   const std::string &title,
                   const std::string &author,
                   const std::string &genre,
                   int pageCount,
                   int issueNumber,
                   bool available)
    : Publication(id, title, author, genre, pageCount, available),
      issueNumber(issueNumber) {}

int Magazine::getIssueNumber() const {
    return issueNumber;
}

void Magazine::setIssueNumber(int issue) {
    issueNumber = issue;
}

std::string Magazine::getType() const {
    return "Magazine";
}
