#include "GameCore/Definition/unit_building_prereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e370
void Unit_BuildingPrereq::SetPrereqBuilding(const char* prereqBuilding) {
    m_PrereqBuilding = prereqBuilding ? prereqBuilding : "";
}

// Linux XP2 RVA 0x221e390
void Unit_BuildingPrereq::SetUnit(const char* unit) {
    m_Unit = unit ? unit : "";
}

// Linux XP2 RVA 0x2276fb0
Unit_BuildingPrereq::Unit_BuildingPrereq() = default;

// Linux XP2 RVA 0x2281a90
// Linux XP2 RVA 0x2281ac0
Unit_BuildingPrereq::~Unit_BuildingPrereq() = default;

// Linux XP2 RVA 0x231ecf0
void Unit_BuildingPrereq::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
