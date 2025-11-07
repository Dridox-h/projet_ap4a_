#pragma once
#include <string>
#include <vector>

class LecteurBadge {
protected:
    int id;
    std::string emplacement;
    std::vector<std::string> badgesAutorises;

public:

    
    explicit LecteurBadge(int id, const std::string& emplacement);
    virtual ~LecteurBadge();

    int getId() const;
    std::string getEmplacement() const;
    const std::vector<std::string>& getBadgesAutorises() const;

    virtual void ajouterBadgeAutorise(const std::string& badgeId);

    // Méthode virtuelle pure 
    virtual void lireBadge(const std::string& idBadge) = 0;
};
