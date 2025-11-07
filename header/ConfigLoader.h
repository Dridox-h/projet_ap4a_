#pragma once

#include <string>
#include <vector>

class Badge;
class LecteurBadge;

namespace ConfigLoader {
    // Charge le fichier de configuration et remplit les vecteurs passés en référence.
    // Format attendu (ligne par ligne, commentaires avec #):
    // badge:<ID>
    // lecteur:<TYPE>;<ID>;<EMPLACEMENT>;<NOM>
    //   TYPE = B for Batiment, S for Salle
    // rule:<LECTEUR_ID>;<BADGE_ID>
    // Exemple:
    // badge:PROF001
    // lecteur:B;1;Entree principale;Bâtiment A
    // rule:1;PROF001
    bool loadConfig(const std::string& path, std::vector<class Badge>& badges, std::vector<class LecteurBadge*>& lecteurs);
}
