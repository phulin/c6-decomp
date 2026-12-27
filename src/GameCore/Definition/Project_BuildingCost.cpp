#include "GameCore/Definition/ProjectBuildingCost.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Project_BuildingCost.cpp.h"









namespace GameCore::Definition {

// Linux XP2 RVA 0x2206840
void Project_BuildingCost::SetConsumedBuildingType(const char * consumedBuildingType) {
    if (consumedBuildingType) {
        m_ConsumedBuildingType = consumedBuildingType;
        m_ConsumedBuildingTypeHash = GameCore::Utilities::MakeHash(consumedBuildingType);
    } else {
        m_ConsumedBuildingType.Empty();
        m_ConsumedBuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2206880
void Project_BuildingCost::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
        m_ProjectTypeHash = GameCore::Utilities::MakeHash(projectType);
    } else {
        m_ProjectType.Empty();
        m_ProjectTypeHash = 0;
    }
}









} // namespace GameCore::Definition
