#include "../header/Serveur.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <sstream>
#include <fstream>
#include <chrono> 

std::string Serveur::getTimestamp() const {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

void Serveur::enregistrerLog(const std::string& message, bool acces_autorise) {
    std::string timestamp = getTimestamp();
    std::string log_complet = timestamp + " - " + message;
    
    // Choix du fichier en fonction du type d'accès
    std::string nom_fichier = acces_autorise ? "a_logs.txt" : "d_logs.txt";
    
    // Ouverture du fichier en mode append
    std::ofstream fichier(nom_fichier, std::ios::app);
    if (fichier.is_open()) {
        fichier << log_complet << std::endl;
        fichier.close();
    } else {
        std::cerr << "Erreur : Impossible d'ouvrir le fichier " << nom_fichier << std::endl;
    }
    
    // On garde aussi le log en mémoire
    logs_.push_back(log_complet);
}

// Constructeurs
Serveur::Serveur() : logs_() {}

Serveur::Serveur(const std::vector<std::string>& logs) : logs_(logs) {}

Serveur::Serveur(const Serveur& other) : logs_(other.logs_) {}

Serveur& Serveur::operator=(const Serveur& other) {
    if (this != &other) {
        logs_ = other.logs_;
    }
    return *this;
}

Serveur::~Serveur() = default;

// Fonction principale : vérifie les accès
bool Serveur::demander_acces(const Badge& badge, const LecteurBadge& lecteur) {
    const std::vector<std::string>& badgesAutorises = lecteur.getBadgesAutorises();
    std::stringstream message;
    bool acces = false;

    message << "Badge " << badge.getId() << " -> Lecteur #" << lecteur.getId();

    for (const auto& id : badgesAutorises) {
        if (badge.getId() == id) {
            message << " : AUTORISÉ";
            std::cout << "Accès autorisé pour le badge " << id << std::endl;
            acces = true;
            break;
        }
    }

    if (!acces) {
        message << " : REFUSÉ";
        std::cout << "Accès refusé pour le badge " << badge.getId() << std::endl;
    }

    // Enregistrement dans le fichier approprié
    enregistrerLog(message.str(), acces);

    return acces;
}
