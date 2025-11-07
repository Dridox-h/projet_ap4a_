#include "../header/LecteurSalle.h"
#include <iostream>

//constructeur
LecteurSalle::LecteurSalle(int id, const std::string& emplacement, const std::string& nomSalle)
    : LecteurBadge(id, emplacement), nom_salle_(nomSalle) {}

//méthode lireBadge
void LecteurSalle::lireBadge(const std::string& idBadge) {
    std::cout << "Lecture du badge " << idBadge
              << " au lecteur de la salle " << nom_salle_ << std::endl;
}