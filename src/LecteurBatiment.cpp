#include "../header/LecteurBatiment.h"
#include <iostream>

//constructeur
LecteurBatiment::LecteurBatiment(int id, const std::string& emplacement, const std::string& nomBatiment)
    : LecteurBadge(id, emplacement), nom_batiment_(nomBatiment) {}

//méthode lireBadge
void LecteurBatiment::lireBadge(const std::string& idBadge) {
    std::cout << "Lecture du badge " << idBadge
              << " au lecteur du bâtiment " << nom_batiment_ << std::endl;
}