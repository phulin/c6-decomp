#include "String/BasicT.inl"
#include "GameCore/Definition/Building_TourismBomb_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Building_TourismBomb_XP2.cpp.h"













namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee260
void Building_TourismBomb_XP2::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}





// Linux XP2 RVA 0x231b070
const char * Building_TourismBomb_XP2::GetTypeName() const {
    return m_BuildingType.c_str();
}



} // namespace GameCore::Definition
