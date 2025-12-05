#pragma once

#include "Publication.h"

class Journal : public Publication {
private:
    int volume;

public:
    Journal();
    Journal(const std::string &id,
            const std::string &title,
            const std::string &author,
            const std::string &genre,
            int pageCount,
            int volume,
            bool available = true);

    int getVolume() const;
    void setVolume(int v);

    std::string getType() const override;
};
