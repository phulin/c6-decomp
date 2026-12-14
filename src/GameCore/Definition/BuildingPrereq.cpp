#include "GameCore/Definition/BuildingPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ed800
void BuildingPrereq::SetBuilding(const char* building) {
    m_Building = building ? building : "";
}

// Linux XP2 RVA 0x21ed820
void BuildingPrereq::SetPrereqBuilding(const char* prereqBuilding) {
    m_PrereqBuilding = prereqBuilding ? prereqBuilding : "";
}

// Linux XP2 RVA 0x22269d0
BuildingPrereq::BuildingPrereq() = default;

// Linux XP2 RVA 0x2279400
// Linux XP2 RVA 0x2279430
BuildingPrereq::~BuildingPrereq() = default;

// Linux XP2 RVA 0x231b160
void BuildingPrereq::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
