#include "GameCore/Definition/technology_prereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2271aa0
TechnologyPrereq::TechnologyPrereq() = default;

// Linux XP2 RVA 0x2280be0
// Linux XP2 RVA 0x2280c10
TechnologyPrereq::~TechnologyPrereq() = default;

// Linux XP2 RVA 0x231e920
void TechnologyPrereq::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
