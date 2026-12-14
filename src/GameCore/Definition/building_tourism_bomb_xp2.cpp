#include "GameCore/Definition/building_tourism_bomb_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee260
void Building_TourismBomb_XP2::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? c6::initialization::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x2227820
Building_TourismBomb_XP2::Building_TourismBomb_XP2() = default;

// Linux XP2 RVA 0x2279680
// Linux XP2 RVA 0x22796b0
Building_TourismBomb_XP2::~Building_TourismBomb_XP2() = default;

// Linux XP2 RVA 0x231b040
void Building_TourismBomb_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b070
const char* Building_TourismBomb_XP2::GetTypeName() const {
    return m_BuildingType.c_str();
}

} // namespace GameCore::Definition
