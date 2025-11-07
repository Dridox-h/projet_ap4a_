#ifndef PERSONNE_H
#define PERSONNE_H

#include "Badge.h"
#include <string>
#include <list>

class Personne : public Badge {
public:
    //Forme canonique de Coplien
    Personne();
    Personne(const std::string& id_badge, const std::string& nom, const std::string& prenom,
             const std::string& type = "", const std::list<int>& portes = {});
    Personne(const Personne& other);
    Personne& operator=(const Personne& other);
    ~Personne();

    // Getters
    const std::string& getNom() const;
    const std::string& getPrenom() const;

private:
    std::string nom_personne;
    std::string prenom_personne;
    std::string type_securite;
    std::list<std::string> id_porte;
};

#endif // PERSONNE_H
