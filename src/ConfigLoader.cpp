#include "../header/ConfigLoader.h"
#include "../header/Badge.h"
#include "../header/LecteurBatiment.h"
#include "../header/LecteurSalle.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>


// Fonction utilitaire pour enlever les espaces en début et fin de chaîne
static inline std::string trim(const std::string& s) {
    auto start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    auto end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// Fonction qui permet d'interpréter le fichier de configuration
bool ConfigLoader::loadConfig(const std::string& path, std::vector<Badge>& badges, std::vector<LecteurBadge*>& lecteurs) {
    std::ifstream file(path);

    // gestion d'erreur d'ouverture
    if (!file.is_open()) {
        std::cerr << "Impossible d'ouvrir le fichier de configuration: " << path << std::endl;
        return false;
    }

    // Lecture ligne par ligne
    std::string line;
    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        // transforme tout en minuscules pour la détection des clés
        std::string lower = line;
        std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

        if (lower.rfind("badge:", 0) == 0) {
            auto val = trim(line.substr(6));
            if (!val.empty()) {
                badges.emplace_back(val);
            }
        } else if (lower.rfind("lecteur:", 0) == 0) {
            auto rest = trim(line.substr(8));
            // expected TYPE;ID;EMPL;NAME
            std::stringstream ss(rest);
            std::string type, idStr, emplacement, name;
            if (!std::getline(ss, type, ';')) continue;
            if (!std::getline(ss, idStr, ';')) continue;
            if (!std::getline(ss, emplacement, ';')) continue;
            if (!std::getline(ss, name, ';')) {
                // name may be optional -> try remaining
                name = "";
            }
            type = trim(type);
            idStr = trim(idStr);
            emplacement = trim(emplacement);
            name = trim(name);
            int id = 0;
            try {
                id = std::stoi(idStr);
            } catch (...) {
                std::cerr << "Lecteur: id non numerique: " << idStr << std::endl;
                continue;
            }

            if (!type.empty() && (type[0] == 'B' || type[0] == 'b')) {
                lecteurs.push_back(new LecteurBatiment(id, emplacement, name));
            } else {
                lecteurs.push_back(new LecteurSalle(id, emplacement, name));
            }
        } else if (lower.rfind("rule:", 0) == 0) {
            auto rest = trim(line.substr(5));
            std::stringstream ss(rest);
            std::string lecteurIdStr, badgeId;
            if (!std::getline(ss, lecteurIdStr, ';')) continue;
            if (!std::getline(ss, badgeId, ';')) continue;
            int lecteurId = 0;
            try {
                lecteurId = std::stoi(trim(lecteurIdStr));
            } catch (...) {
                std::cerr << "Rule: lecteur id non numerique: " << lecteurIdStr << std::endl;
                continue;
            }
            badgeId = trim(badgeId);
            // recherche du lecteur avec l'id
            bool assigned = false;
            for (auto* lecteur : lecteurs) {
                if (lecteur->getId() == lecteurId) {
                    lecteur->ajouterBadgeAutorise(badgeId);
                    assigned = true;
                    break;
                }
            }
            if (!assigned) {
                std::cerr << "Regle: lecteur introuvable id=" << lecteurId << " pour badge=" << badgeId << std::endl;
            }
        } else {
        }
    }

    file.close();
    return true;
}
