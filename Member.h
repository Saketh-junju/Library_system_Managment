#pragma once

#include <string>
#include <vector>
#include <algorithm>

template <typename IdType>
class Member {
private:
    std::string memberId;
    std::string name;
    std::vector<IdType> borrowedPublications;

public:
    Member() = default;

    Member(const std::string &memberId, const std::string &name)
        : memberId(memberId), name(name) {}

    // Getters
    const std::string &getMemberId() const {
        return memberId;
    }

    const std::string &getName() const {
        return name;
    }

    const std::vector<IdType> &getBorrowedPublications() const {
        return borrowedPublications;
    }

    // Setters
    void setMemberId(const std::string &id) {
        memberId = id;
    }

    void setName(const std::string &newName) {
        name = newName;
    }

    // Borrow / return
    bool hasBorrowed(const IdType &pubId) const {
        return std::find(borrowedPublications.begin(),
                         borrowedPublications.end(),
                         pubId) != borrowedPublications.end();
    }

    void addBorrowed(const IdType &pubId) {
        if (!hasBorrowed(pubId)) {
            borrowedPublications.push_back(pubId);
        }
    }

    bool removeBorrowed(const IdType &pubId) {
        auto it = std::find(borrowedPublications.begin(),
                            borrowedPublications.end(),
                            pubId);
        if (it != borrowedPublications.end()) {
            borrowedPublications.erase(it);
            return true;
        }
        return false;
    }
};
