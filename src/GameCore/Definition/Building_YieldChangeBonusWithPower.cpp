#include "String/BasicT.inl"
#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Building_YieldChangeBonusWithPower.cpp.h"













namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee7a0
void Building_YieldChangeBonusWithPower::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}











} // namespace GameCore::Definition
