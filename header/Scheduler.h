#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>
#include <string>
#include <chrono>
#include "Badge.h"
#include "LecteurBadge.h"
#include "Serveur.h"

// Structure pour stocker les événements d'accès
struct EvenementAcces {
    std::string timestamp;
    std::string type;
    std::string id_badge;
    int id_lecteur;
    bool acces_autorise;
};

class Scheduler {
public:
    Scheduler();
    ~Scheduler();

    // Simulation principale avec timestamps
    void simuler(std::vector<Badge>& badges, std::vector<LecteurBadge*>& lecteurs, Serveur& serveur);

private:
    // Méthode pour enregistrer un événement
    void enregistrerEvenement(const std::string& type, 
                            const std::string& id_badge, 
                            int id_lecteur, 
                            bool acces_autorise);

    // Méthode pour obtenir un timestamp formaté
    std::string getTimestamp() const;

    std::vector<EvenementAcces> historique_; // Historique des événements
    std::chrono::system_clock::time_point debut_simulation_;
    int intervalle_ms_ = 1000; // Intervalle entre les événements (1 seconde par défaut)
};

#endif // SCHEDULER_H