#include "../header/LecteurBadge.h"

LecteurBadge::LecteurBadge(int id_, const std::string& emplacement_)
	: id(id_), emplacement(emplacement_) {}

LecteurBadge::~LecteurBadge() = default;

int LecteurBadge::getId() const { return id; }

std::string LecteurBadge::getEmplacement() const { return emplacement; }

const std::vector<std::string>& LecteurBadge::getBadgesAutorises() const { return badgesAutorises; }

void LecteurBadge::ajouterBadgeAutorise(const std::string& badgeId) {
	badgesAutorises.push_back(badgeId);
}
