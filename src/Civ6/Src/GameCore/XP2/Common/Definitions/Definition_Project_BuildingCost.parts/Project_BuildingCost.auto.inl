#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.parts/ProjectBuildingCost.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Project_BuildingCost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Project_BuildingCost::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Project_BuildingCost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Project_BuildingCost::GetProjectTypeHash() const {
    return m_ProjectTypeHash;
}
namespace GameCore::Definition {
inline void Project_BuildingCost::SetConsumedBuildingType(const char * consumedBuildingType) {
    if (consumedBuildingType) {
        m_ConsumedBuildingType = consumedBuildingType;
        m_ConsumedBuildingTypeHash = GameCore::Utilities::MakeHash(consumedBuildingType);
    } else {
        m_ConsumedBuildingType.Empty();
        m_ConsumedBuildingTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Project_BuildingCost::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
        m_ProjectTypeHash = GameCore::Utilities::MakeHash(projectType);
    } else {
        m_ProjectType.Empty();
        m_ProjectTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Project_BuildingCost::SetConsumedBuildingReference(const GameCore::Definition::Building * consumedBuildingReference) { m_ConsumedBuildingReference = consumedBuildingReference; }
}
namespace GameCore::Definition {
inline void Project_BuildingCost::SetProjectReference(const GameCore::Definition::Project * projectReference) { m_ProjectReference = projectReference; }
}
namespace GameCore::Definition {
inline void Project_BuildingCost::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
