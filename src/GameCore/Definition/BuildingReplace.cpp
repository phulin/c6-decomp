#include "String/BasicT.inl"
#include "GameCore/Definition/BuildingReplace.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BuildingReplace.cpp.h"









namespace GameCore::Definition {

// Linux XP2 RVA 0x21ed920
void BuildingReplace::SetCivUniqueBuildingType(const char * civUniqueBuildingType) {
    if (civUniqueBuildingType) {
        m_CivUniqueBuildingType = civUniqueBuildingType;
        m_CivUniqueBuildingTypeHash = GameCore::Utilities::MakeHash(civUniqueBuildingType);
    } else {
        m_CivUniqueBuildingType.Empty();
        m_CivUniqueBuildingTypeHash = 0;
    }
}













} // namespace GameCore::Definition
