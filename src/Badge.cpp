#include "../header/Badge.h"

// Forme canonique de Coplien
Badge::Badge() : id_badge("") {}

Badge::Badge(const std::string& id_badge) : id_badge(id_badge) {}

Badge::Badge(const Badge& other) : id_badge(other.id_badge) {}

Badge::~Badge() = default;


// Surcharge de l'opérateur d'affectation
Badge& Badge::operator=(const Badge& other) {
    if (this != &other) {
        id_badge = other.id_badge;
    }
    return *this;
}


// Getters et Setters
std::string Badge::getId() const {
    return id_badge;
}

void Badge::setId(const std::string& id) {
    id_badge = id;
}
