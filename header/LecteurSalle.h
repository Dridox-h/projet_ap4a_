#pragma once
#include "LecteurBadge.h"
#include <string>

class LecteurSalle : public LecteurBadge {
private:
    std::string nom_salle_;
public:
    LecteurSalle(int id, const std::string& emplacement, const std::string& nomSalle);

    void lireBadge(const std::string& idBadge) override;
};
