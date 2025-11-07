#pragma once
#include <string>

class Badge {
private:
    std::string id_badge;

public:
    Badge();
    explicit Badge(const std::string& id_badge);
    Badge(const Badge& other);
    Badge& operator=(const Badge& other);
    ~Badge();

    std::string getId() const;
    void setId(const std::string& id);
};
