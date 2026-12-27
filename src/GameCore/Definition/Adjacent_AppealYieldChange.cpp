#include "String/BasicT.inl"
#include "GameCore/Definition/Adjacent_AppealYieldChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Adjacent_AppealYieldChange.cpp.h"

























namespace GameCore::Definition {

// Linux XP2 RVA 0x21e7d50
void Adjacent_AppealYieldChange::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}















} // namespace GameCore::Definition
