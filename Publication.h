#pragma once

#include <string>

class Publication {
protected:
    std::string id;
    std::string title;
    std::string author;
    std::string genre;
    int pageCount;
    bool available;

public:
    Publication();
    Publication(const std::string &id,
                const std::string &title,
                const std::string &author,
                const std::string &genre,
                int pageCount,
                bool available = true);

    virtual ~Publication() = default;

    // Getters
    const std::string &getId() const;
    const std::string &getTitle() const;
    const std::string &getAuthor() const;
    const std::string &getGenre() const;
    int getPageCount() const;
    bool isAvailable() const;

    // Setters
    void setId(const std::string &id);
    void setTitle(const std::string &title);
    void setAuthor(const std::string &author);
    void setGenre(const std::string &genre);
    void setPageCount(int pages);
    void setAvailable(bool available);

    // For identifying derived type (Book, Magazine, etc.)
    virtual std::string getType() const = 0;
};
