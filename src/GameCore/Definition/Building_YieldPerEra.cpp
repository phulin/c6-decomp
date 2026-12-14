#include "GameCore/Definition/Building_YieldPerEra.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eea60
void Building_YieldPerEra::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21eeaa0
void Building_YieldPerEra::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? GameCore::Utilities::MakeHash(yieldType) : 0;
}

// Linux XP2 RVA 0x2228330
Building_YieldPerEra::Building_YieldPerEra() = default;

// Linux XP2 RVA 0x2279820
// Linux XP2 RVA 0x2279850
Building_YieldPerEra::~Building_YieldPerEra() = default;

// Linux XP2 RVA 0x231b110
void Building_YieldPerEra::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
