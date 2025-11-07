#pragma once
#include <vector>
#include <string>
#include <fstream>
#include "Badge.h"
#include "LecteurBadge.h"

class Serveur {
private:
    std::vector<std::string> logs_;
    std::string getTimestamp() const;  // Pour horodater les logs
    void enregistrerLog(const std::string& message, bool acces_autorise);

public:
    // forme canonique de Coplien
    Serveur();
    Serveur(const std::vector<std::string>& logs);
    Serveur(const Serveur& other);
    Serveur& operator=(const Serveur& other);
    ~Serveur();

    //Accès principal : vérifie les droits d'accès
    bool demander_acces(const Badge& badge, const LecteurBadge& lecteur);
};
