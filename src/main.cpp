#include "../header/Scheduler.h"
#include "../header/Badge.h"
#include "../header/ConfigLoader.h"
#include "../header/LecteurBadge.h"
#include "../header/LecteurSalle.h"
#include "../header/LecteurBatiment.h"
#include "../header/Serveur.h"
#include <iostream>
#include <vector>
#include <memory>

int main() {
    // Charger la configuration depuis un fichier (voir src/config.txt)
    std::vector<Badge> badges;
    std::vector<LecteurBadge*> lecteurs;
    bool loaded = ConfigLoader::loadConfig("config.txt", badges, lecteurs);
    if (!loaded) {
        std::cerr << "Échec du chargement de la configuration, utilisation du mode par défaut." << std::endl;
        // fallback minimal si nécessaire
        badges.push_back(Badge("PROF001"));
        badges.push_back(Badge("ETU001"));
        badges.push_back(Badge("ADM001"));
        badges.push_back(Badge("SEC001"));
        lecteurs.push_back(new LecteurBatiment(1, "Entrée principale", "Bâtiment A"));
        lecteurs.push_back(new LecteurSalle(3, "1er étage", "Salle 101"));
    }
    // Création du serveur
    Serveur serveur;

    // Création et lancement du scheduler
    Scheduler scheduler;
    
    std::cout << "Démarrage de la simulation de contrôle d'accès" << std::endl;
    std::cout << "Badges en circulation : " << badges.size() << std::endl;
    std::cout << "Points d'accès actifs : " << lecteurs.size() << std::endl;
    std::cout << "\nLa simulation va couvrir une journée de 8h à 20h..." << std::endl;
    
    // Lancement de la simulation
    scheduler.simuler(badges, lecteurs, serveur);

    // Nettoyage
    for (auto* lecteur : lecteurs) {
        delete lecteur;
    }

    return 0;
}