#include "String/BasicT.inl"
#include "GameCore/Definition/Building_YieldPerEra.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Building_YieldPerEra.cpp.h"















namespace GameCore::Definition {

// Linux XP2 RVA 0x21eea60
void Building_YieldPerEra::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21eeaa0
void Building_YieldPerEra::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}





} // namespace GameCore::Definition
