#pragma once
#include "LecteurBadge.h"
#include <string>

class LecteurBatiment : public LecteurBadge {
private:
    std::string nom_batiment_;
public:
    LecteurBatiment(int id, const std::string& emplacement, const std::string& nomBatiment);

    void lireBadge(const std::string& idBadge) override;
};
