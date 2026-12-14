#include "GameCore/Definition/building_great_person_point.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21edcf0
void Building_GreatPersonPoint::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
}

// Linux XP2 RVA 0x21edd10
void Building_GreatPersonPoint::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
}

// Linux XP2 RVA 0x22270b0
Building_GreatPersonPoint::Building_GreatPersonPoint() = default;

// Linux XP2 RVA 0x2279540
// Linux XP2 RVA 0x2279570
Building_GreatPersonPoint::~Building_GreatPersonPoint() = default;

// Linux XP2 RVA 0x231b010
void Building_GreatPersonPoint::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
