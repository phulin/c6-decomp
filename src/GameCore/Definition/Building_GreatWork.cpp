#include "GameCore/Definition/Building_GreatWork.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ede30
void Building_GreatWork::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
}

// Linux XP2 RVA 0x21ede50
void Building_GreatWork::SetGreatWorkSlotType(const char* greatWorkSlotType) {
    m_GreatWorkSlotType = greatWorkSlotType ? greatWorkSlotType : "";
    m_GreatWorkSlotTypeHash = greatWorkSlotType ? GameCore::Utilities::MakeHash(greatWorkSlotType) : 0;
}

// Linux XP2 RVA 0x21ede90
void Building_GreatWork::SetThemingBonusDescription(const char* themingBonusDescription) {
    if (themingBonusDescription) m_ThemingBonusDescription = themingBonusDescription;
    else m_ThemingBonusDescription.reset();
}

// Linux XP2 RVA 0x2227330
Building_GreatWork::Building_GreatWork() = default;

// Linux XP2 RVA 0x22795a0
// Linux XP2 RVA 0x22795e0
Building_GreatWork::~Building_GreatWork() = default;

// Linux XP2 RVA 0x231b020
void Building_GreatWork::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
