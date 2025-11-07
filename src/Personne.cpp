#include <string>
#include <list>
#include "../header/Badge.h"

class Personne : public Badge {
private:
    std::string nom_personne;
    std::string prenom_personne;
    std::string type_securite;
    std::list<int> id_porte;

public:
    // Constructeur par défaut
    Personne()
        : Badge(),
          nom_personne(""),
          prenom_personne(""),
          type_securite(""),
          id_porte() {}

    // Constructeur paramétré
    Personne(const std::string& id_badge, const std::string& nom, const std::string& prenom,
             const std::string& type = "", const std::list<int>& portes = {})
        : Badge(id_badge),
          nom_personne(nom),
          prenom_personne(prenom),
          type_securite(type),
          id_porte(portes) {}

    // Constructeur de copie
    Personne(const Personne& other)
        : Badge(other),
          nom_personne(other.nom_personne),
          prenom_personne(other.prenom_personne),
          type_securite(other.type_securite),
          id_porte(other.id_porte) {}

    // Opérateur d’affectation
    Personne& operator=(const Personne& other) {
        if (this != &other) {
            Badge::operator=(other);
            nom_personne = other.nom_personne;
            prenom_personne = other.prenom_personne;
            type_securite = other.type_securite;
            id_porte = other.id_porte;
        }
        return *this;
    }

    // Destructeur
    ~Personne() {}
};
