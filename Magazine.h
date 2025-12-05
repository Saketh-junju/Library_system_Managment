#pragma once

#include "Publication.h"

class Magazine : public Publication {
private:
    int issueNumber;

public:
    Magazine();
    Magazine(const std::string &id,
             const std::string &title,
             const std::string &author,
             const std::string &genre,
             int pageCount,
             int issueNumber,
             bool available = true);

    int getIssueNumber() const;
    void setIssueNumber(int issue);

    std::string getType() const override;
};
