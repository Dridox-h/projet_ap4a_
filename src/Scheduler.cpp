#include "../header/Scheduler.h"
#include <iostream>
#include <iomanip>
#include <thread>
#include <random>
#include <sstream>

Scheduler::Scheduler() {
    debut_simulation_ = std::chrono::system_clock::now();
}

Scheduler::~Scheduler() = default;

std::string Scheduler::getTimestamp() const {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

void Scheduler::enregistrerEvenement(const std::string& type, 
                                   const std::string& id_badge, 
                                   int id_lecteur, 
                                   bool acces_autorise) {
    EvenementAcces evt{
        getTimestamp(),
        type,
        id_badge,
        id_lecteur,
        acces_autorise
    };
    
    historique_.push_back(evt);
    
    // Affichage en temps réel
    std::cout << "[" << evt.timestamp << "] "
              << evt.type << " - Badge: " << evt.id_badge 
              << " → Lecteur #" << evt.id_lecteur
              << " : " << (evt.acces_autorise ? " Autorisé" : " Refusé")
              << std::endl;
}
//fonction principale de simulation
void Scheduler::simuler(std::vector<Badge>& badges, std::vector<LecteurBadge*>& lecteurs, Serveur& serveur) {
    std::cout << "\n====== Démarrage de la simulation d'accès ======\n" << std::endl;
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist_badges(0, badges.size() - 1);
    std::uniform_int_distribution<> dist_lecteurs(0, lecteurs.size() - 1);
    std::uniform_int_distribution<> dist_evenements(1, 5); // 1 à 5 événements par heure
    
    // Simulation d'une journée (8h-20h)
    for (int heure = 8; heure < 20; ++heure) {
        std::cout << "\n=== " << std::setfill('0') << std::setw(2) << heure 
                 << ":00 ===" << std::endl;
        
        // Génération d'événements aléatoires pour cette heure
        int nb_evenements = dist_evenements(gen);
        
        for (int i = 0; i < nb_evenements; ++i) {
            // Sélection aléatoire d'un badge et d'un lecteur
            int idx_badge = dist_badges(gen);
            int idx_lecteur = dist_lecteurs(gen);
            
            Badge& badge = badges[idx_badge];
            LecteurBadge* lecteur = lecteurs[idx_lecteur];
            
            // Simulation de la tentative d'accès
            bool acces = serveur.demander_acces(badge, *lecteur);
            
            // Enregistrement de l'événement
            enregistrerEvenement(
                "Tentative d'accès",
                badge.getId(),
                lecteur->getId(),
                acces
            );
            
            // Délai entre les événements
            std::this_thread::sleep_for(std::chrono::milliseconds(intervalle_ms_));
        }
        
        // Pause entre les heures (accélérée pour la simulation)
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
    
    // Statistiques de fin de simulation
    std::cout << "\n====== Fin de la simulation ======" << std::endl;
    std::cout << "Nombre total d'événements : " << historique_.size() << std::endl;
    
    int acces_autorises = 0;
    for (const auto& evt : historique_) {
        if (evt.acces_autorise) acces_autorises++;
    }
    
    std::cout << "Accès autorisés : " << acces_autorises << std::endl;
    std::cout << "Accès refusés : " << historique_.size() - acces_autorises << std::endl;
}
