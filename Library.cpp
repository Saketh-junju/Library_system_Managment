#include "Library.h"
#include "Book.h"
#include "Magazine.h"
#include "Journal.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

using std::cout;
using std::cerr;
using std::endl;

// ----- Publication management -----

void Library::addPublication(const std::shared_ptr<Publication> &pub) {
    publications.push_back(pub);
}

bool Library::removePublication(const std::string &id) {
    auto it = std::remove_if(publications.begin(), publications.end(),
                             [&id](const std::shared_ptr<Publication> &p) {
                                 return p->getId() == id;
                             });
    if (it != publications.end()) {
        publications.erase(it, publications.end());
        return true;
    }
    cerr << "[ERROR] Publication with ID " << id << " not found.\n";
    return false;
}

std::shared_ptr<Publication> Library::findPublicationById(const std::string &id) const {
    for (const auto &p : publications) {
        if (p->getId() == id) {
            return p;
        }
    }
    return nullptr;
}

std::vector<std::shared_ptr<Publication>>
Library::searchByTitle(const std::string &title) const {
    std::vector<std::shared_ptr<Publication>> result;
    for (const auto &p : publications) {
        if (p->getTitle() == title) {
            result.push_back(p);
        }
    }
    return result;
}

void Library::displayAvailablePublications() const {
    cout << "=== Available Publications ===\n";
    for (const auto &p : publications) {
        if (p->isAvailable()) {
            cout << p->getId() << " - " << p->getTitle()
                 << " (" << p->getType() << ")\n";
        }
    }
}

// ----- Member management -----

void Library::addMember(const MemberType &member) {
    members.push_back(member);
}

bool Library::removeMember(const std::string &memberId) {
    auto it = std::remove_if(members.begin(), members.end(),
                             [&memberId](const MemberType &m) {
                                 return m.getMemberId() == memberId;
                             });
    if (it != members.end()) {
        members.erase(it, members.end());
        return true;
    }
    cerr << "[ERROR] Member with ID " << memberId << " not found.\n";
    return false;
}

Library::MemberType *Library::findMemberById(const std::string &memberId) {
    for (auto &m : members) {
        if (m.getMemberId() == memberId) {
            return &m;
        }
    }
    return nullptr;
}

const Library::MemberType *Library::findMemberById(const std::string &memberId) const {
    for (const auto &m : members) {
        if (m.getMemberId() == memberId) {
            return &m;
        }
    }
    return nullptr;
}

void Library::displayAllMembers() const {
    cout << "=== Members ===\n";
    for (const auto &m : members) {
        cout << m.getMemberId() << " - " << m.getName() << "\n";
    }
}

// ----- Borrowing / Returning -----

bool Library::borrowPublication(const std::string &memberId,
                                const std::string &pubId) {
    MemberType *member = findMemberById(memberId);
    if (!member) {
        cerr << "[ERROR] Member " << memberId << " not found.\n";
        return false;
    }

    auto pub = findPublicationById(pubId);
    if (!pub) {
        cerr << "[ERROR] Publication " << pubId << " not found.\n";
        return false;
    }

    if (!pub->isAvailable()) {
        cerr << "[ERROR] Publication " << pubId << " is not available.\n";
        return false;
    }

    if (member->hasBorrowed(pubId)) {
        cerr << "[ERROR] Member " << memberId
             << " has already borrowed " << pubId << ".\n";
        return false;
    }

    pub->setAvailable(false);
    member->addBorrowed(pubId);

    cout << "[OK] Member " << member->getName()
         << " (" << member->getMemberId() << ") borrowed "
         << pub->getTitle() << " [" << pub->getId() << "].\n";

    return true;
}

bool Library::returnPublication(const std::string &memberId,
                                const std::string &pubId) {
    MemberType *member = findMemberById(memberId);
    if (!member) {
        cerr << "[ERROR] Member " << memberId << " not found.\n";
        return false;
    }

    auto pub = findPublicationById(pubId);
    if (!pub) {
        cerr << "[ERROR] Publication " << pubId << " not found.\n";
        return false;
    }

    if (!member->hasBorrowed(pubId)) {
        cerr << "[ERROR] Member " << memberId
             << " has not borrowed " << pubId << ".\n";
        return false;
    }

    if (pub->isAvailable()) {
        cerr << "[WARNING] Publication " << pubId
             << " was already marked as available.\n";
    }

    pub->setAvailable(true);
    member->removeBorrowed(pubId);

    cout << "[OK] Member " << member->getName()
         << " (" << member->getMemberId() << ") returned "
         << pub->getTitle() << " [" << pub->getId() << "].\n";

    return true;
}

// ----- File I/O: BOOKS (simpler manual parser for quoted fields) -----

bool Library::loadBooks(const std::string &filename) {
    std::ifstream in(filename);
    if (!in) {
        cerr << "[ERROR] Could not open books file: " << filename << "\n";
        return false;
    }

    publications.clear();

    std::string line;
    int count = 0;

    while (std::getline(in, line)) {
        if (line.empty())
            continue;

        // Example line:
        // B101 "The Power of Positive Thinking" "Norman Vincent Peale" "Motivational, Spirituality" 240 1

        // 1) Extract ID (everything before first space)
        std::istringstream issId(line);
        std::string id;
        if (!(issId >> id)) {
            cerr << "[WARNING] Skipping malformed book line (no ID): "
                 << line << "\n";
            continue;
        }

        // 2) Use positions of quotes to extract title, author, genre
        auto findQuote = [&](size_t start) -> size_t {
            return line.find('"', start);
        };

        size_t q1 = findQuote(0);
        size_t q2 = findQuote(q1 + 1);
        size_t q3 = findQuote(q2 + 1);
        size_t q4 = findQuote(q3 + 1);
        size_t q5 = findQuote(q4 + 1);
        size_t q6 = findQuote(q5 + 1);

        if (q1 == std::string::npos || q2 == std::string::npos ||
            q3 == std::string::npos || q4 == std::string::npos ||
            q5 == std::string::npos || q6 == std::string::npos) {
            cerr << "[WARNING] Skipping malformed book line (missing quotes): "
                 << line << "\n";
            continue;
        }

        std::string title  = line.substr(q1 + 1, q2 - q1 - 1);
        std::string author = line.substr(q3 + 1, q4 - q3 - 1);
        std::string genre  = line.substr(q5 + 1, q6 - q5 - 1);

        // 3) After the 6th quote, the rest of the line should be: pageCount [availability]
        std::string rest = line.substr(q6 + 1); // from after the last quote
        std::istringstream issRest(rest);

        int pageCount = 0;
        if (!(issRest >> pageCount)) {
            cerr << "[WARNING] Skipping malformed book line (page count): "
                 << line << "\n";
            continue;
        }

        int availabilityInt = 1; // default available
        if (!(issRest >> availabilityInt)) {
            // availability missing; keep default = 1
        }

        bool available = (availabilityInt != 0);

        auto book = std::make_shared<Book>(
            id,
            title,
            author,
            genre,
            pageCount,
            available
        );

        publications.push_back(book);
        ++count;
    }

    cout << "[OK] Loaded " << count
         << " publications from " << filename << ".\n";

    return true;
}

// ----- File I/O: MEMBERS -----

bool Library::loadMembers(const std::string &filename) {
    std::ifstream in(filename);
    if (!in) {
        cerr << "[ERROR] Could not open members file: " << filename << "\n";
        return false;
    }

    members.clear();

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        std::string memberId;
        std::string name;

        if (!(iss >> memberId >> name)) {
            cerr << "[WARNING] Skipping malformed member line: " << line << "\n";
            continue;
        }

        MemberType member(memberId, name);

        std::string borrowedId;
        while (iss >> borrowedId) {
            member.addBorrowed(borrowedId);

            // Mark borrowed publications as unavailable if present
            auto pub = findPublicationById(borrowedId);
            if (pub) {
                pub->setAvailable(false);
            }
        }

        members.push_back(member);
    }

    cout << "[OK] Loaded " << members.size()
         << " members from " << filename << ".\n";

    return true;
}

bool Library::saveBooks(const std::string &filename) const {
    std::ofstream out(filename);
    if (!out) {
        cerr << "[ERROR] Could not open books file for writing: "
             << filename << "\n";
        return false;
    }

    for (const auto &p : publications) {
        out << p->getId() << " "
            << "\"" << p->getTitle() << "\" "
            << "\"" << p->getAuthor() << "\" "
            << "\"" << p->getGenre() << "\" "
            << p->getPageCount() << " "
            << (p->isAvailable() ? 1 : 0) << "\n";
    }

    cout << "[OK] Saved " << publications.size()
         << " publications to " << filename << ".\n";

    return true;
}

bool Library::saveMembers(const std::string &filename) const {
    std::ofstream out(filename);
    if (!out) {
        cerr << "[ERROR] Could not open members file for writing: "
             << filename << "\n";
        return false;
    }

    for (const auto &m : members) {
        out << m.getMemberId() << " "
            << m.getName();

        for (const auto &pubId : m.getBorrowedPublications()) {
            out << " " << pubId;
        }
        out << "\n";
    }

    cout << "[OK] Saved " << members.size()
         << " members to " << filename << ".\n";

    return true;
}
