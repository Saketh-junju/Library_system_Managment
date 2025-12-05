#pragma once

#include "Publication.h"
#include <string>

class Book : public Publication {
private:
    // Optional extra attribute, if you want to mention in report
    std::string isbn;

public:
    Book();
    Book(const std::string &id,
         const std::string &title,
         const std::string &author,
         const std::string &genre,
         int pageCount,
         bool available = true,
         const std::string &isbn = "");

    const std::string &getIsbn() const;
    void setIsbn(const std::string &isbn);

    std::string getType() const override;
};
