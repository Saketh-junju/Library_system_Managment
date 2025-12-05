#include <iostream>
#include <memory>
#include <string>

#include "Library.h"
#include "Book.h"

int main() {
    using std::cout;
    using std::endl;
    using std::string;
    using std::shared_ptr;
    using std::make_shared;

    cout << "=============================================\n";
    cout << "   Library Management System - Test Run\n";
    cout << "=============================================\n\n";

    Library lib;

    cout << "[SCENARIO 1] Loading sample data files...\n";

    bool booksLoaded = lib.loadBooks("books.txt");
    bool membersLoaded = lib.loadMembers("members.txt");

    if (booksLoaded && membersLoaded) {
        cout << "[OK] Loaded books.txt and members.txt successfully.\n\n";
    } else {
        cout << "[ERROR] Failed to load one or both data files. Cannot continue all scenarios.\n\n";
    }

    cout << "[SCENARIO 2] Adding new book \"The Power of Positive Thinking\"...\n";

    string newBookId = "B200";

    shared_ptr<Book> newBook = make_shared<Book>(
        newBookId,
        "The Power of Positive Thinking",
        "Norman Vincent Peale",
        "Motivational, spiritual",
        240,
        true
    );

    lib.addPublication(newBook);

    cout << "[OK] Added new book with ID " << newBookId
         << " (\"The Power of Positive Thinking\").\n\n";

    cout << "[SCENARIO 3] Adding new member \"Jane\"...\n";

    string janeId = "M110";

    Library::MemberType jane(janeId, "Jane");
    lib.addMember(jane);

    cout << "[OK] Added new member Jane with ID " << janeId << ".\n\n";

    cout << "[SCENARIO 4] Member Ben borrows book B106...\n";

    bool borrowBenB106 = lib.borrowPublication("M106", "B106");

    if (borrowBenB106) {
        cout << "[OK] Ben successfully borrowed B106.\n\n";
    } else {
        cout << "[INFO] Borrowing B106 for Ben failed (see error message above).\n\n";
    }

    cout << "[SCENARIO 5] Member Ben returns book B106...\n";

    bool returnBenB106 = lib.returnPublication("M106", "B106");

    if (returnBenB106) {
        cout << "[OK] Ben successfully returned B106.\n\n";
    } else {
        cout << "[INFO] Returning B106 for Ben failed (see error message above).\n\n";
    }

    cout << "[SCENARIO 6] Searching for \"Awaken the Giant Within\" by \"Tony Robbins\"...\n";

    const string searchTitle  = "Awaken the Giant Within";
    const string searchAuthor = "Tony Robbins";

    auto matches = lib.searchByTitle(searchTitle);

    bool foundMatch = false;
    for (const auto &pub : matches) {
        if (pub->getAuthor() == searchAuthor) {
            cout << "[OK] Found matching book: "
                 << pub->getId() << " - "
                 << pub->getTitle() << " by "
                 << pub->getAuthor() << ".\n";
            foundMatch = true;
        }
    }

    if (!foundMatch) {
        cout << "[INFO] No book found with that exact title and author.\n";
    }
    cout << endl;

    cout << "[SCENARIO 7] Member Chen borrows book B109...\n";

    bool borrowChenB109 = lib.borrowPublication("M109", "B109");

    if (borrowChenB109) {
        cout << "[OK] Chen successfully borrowed B109.\n\n";
    } else {
        cout << "[INFO] Borrowing B109 for Chen failed (see error message above).\n\n";
    }

    cout << "[SCENARIO 8] Saving updated data to new files...\n";

    bool booksSaved   = lib.saveBooks("books_updated.txt");
    bool membersSaved = lib.saveMembers("members_updated.txt");

    if (booksSaved && membersSaved) {
        cout << "[OK] Saved updated data to books_updated.txt and members_updated.txt.\n\n";
    } else {
        cout << "[ERROR] Failed to save one or both updated data files.\n\n";
    }

    cout << "=============================================\n";
    cout << "   Entering Interactive Library Menu\n";
    cout << "=============================================\n\n";

    while (true) {
        cout << "=========== Library Menu ===========" << endl;
        cout << "1. List available publications" << endl;
        cout << "2. List all members" << endl;
        cout << "3. Search for a book by title" << endl;
        cout << "4. Search for a book by title and author" << endl;
        cout << "5. Borrow a book" << endl;
        cout << "6. Return a book" << endl;
        cout << "0. Quit" << endl;
        cout << "Choose an option: ";

        int choice;
        if (!(std::cin >> choice)) {
            cout << "Invalid input. Exiting interactive mode.\n";
            break;
        }

        if (choice == 0) {
            cout << "Exiting interactive mode.\n\n";
            break;
        }

        if (choice == 1) {
            lib.displayAvailablePublications();
            cout << endl;
        } else if (choice == 2) {
            lib.displayAllMembers();
            cout << endl;
        } else if (choice == 3) {
            std::string title;
            cout << "Enter title to search: ";
            std::getline(std::cin >> std::ws, title);

            auto results = lib.searchByTitle(title);
            if (results.empty()) {
                cout << "[INFO] No publications found with that title.\n\n";
            } else {
                cout << "[OK] Found:\n";
                for (const auto &p : results) {
                    cout << " - " << p->getId() << ": "
                         << p->getTitle() << " by " << p->getAuthor() << endl;
                }
                cout << endl;
            }
        } else if (choice == 4) {
            std::string t, a;
            cout << "Enter book title: ";
            std::getline(std::cin >> std::ws, t);
            cout << "Enter author name: ";
            std::getline(std::cin, a);

            auto results = lib.searchByTitle(t);
            bool any = false;
            for (const auto &p : results) {
                if (p->getAuthor() == a) {
                    if (!any) {
                        cout << "[OK] Exact matches:\n";
                        any = true;
                    }
                    cout << " - " << p->getId() << ": "
                         << p->getTitle() << " by " << p->getAuthor() << endl;
                }
            }
            if (!any) {
                cout << "[INFO] No exact matches for that title and author.\n";
            }
            cout << endl;
        } else if (choice == 5) {
            std::string mid, bid;
            cout << "Enter member ID: ";
            std::cin >> mid;
            cout << "Enter book/publication ID to borrow: ";
            std::cin >> bid;

            bool ok = lib.borrowPublication(mid, bid);
            if (ok) {
                cout << "[OK] " << mid << " successfully borrowed " << bid << ".\n\n";
            } else {
                cout << "[INFO] Borrow failed. See error message above.\n\n";
            }
        } else if (choice == 6) {
            std::string mid, bid;
            cout << "Enter member ID: ";
            std::cin >> mid;
            cout << "Enter book/publication ID to return: ";
            std::cin >> bid;

            bool ok = lib.returnPublication(mid, bid);
            if (ok) {
                cout << "[OK] " << mid << " successfully returned " << bid << ".\n\n";
            } else {
                cout << "[INFO] Return failed. See error message above.\n\n";
            }
        } else {
            cout << "Unknown option.\n\n";
        }
    }

    cout << "=============================================\n";
    cout << "       Library Management System - End\n";
    cout << "=============================================\n";

    return 0;
}
