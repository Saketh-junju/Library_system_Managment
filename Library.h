#pragma once

#include <vector>
#include <memory>
#include <string>
#include "Publication.h"
#include "Member.h"

class Library {
public:
    using MemberType = Member<std::string>;

private:
    // All books/magazines/journals stored as Publication pointers
    std::vector<std::shared_ptr<Publication>> publications;
    std::vector<MemberType> members;

public:
    Library() = default;

    // ----- Publication management -----
    void addPublication(const std::shared_ptr<Publication> &pub);
    bool removePublication(const std::string &id);

    std::shared_ptr<Publication> findPublicationById(const std::string &id) const;
    std::vector<std::shared_ptr<Publication>> searchByTitle(const std::string &title) const;

    void displayAvailablePublications() const;

    // ----- Member management -----
    void addMember(const MemberType &member);
    bool removeMember(const std::string &memberId);

    MemberType *findMemberById(const std::string &memberId);
    const MemberType *findMemberById(const std::string &memberId) const;

    void displayAllMembers() const;

    // ----- Borrowing / Returning -----
    bool borrowPublication(const std::string &memberId, const std::string &pubId);
    bool returnPublication(const std::string &memberId, const std::string &pubId);

    // ----- File I/O -----
    bool loadBooks(const std::string &filename);
    bool loadMembers(const std::string &filename);

    bool saveBooks(const std::string &filename) const;
    bool saveMembers(const std::string &filename) const;
};
