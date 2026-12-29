#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::BuildingPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::BuildingPrereq::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BuildingPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void BuildingPrereq::SetBuilding(const char * building) {
    if (building) {
        m_Building = building;
    } else {
        m_Building.Empty();
    }
}
}
namespace GameCore::Definition {
inline void BuildingPrereq::SetPrereqBuilding(const char * prereqBuilding) {
    if (prereqBuilding) {
        m_PrereqBuilding = prereqBuilding;
    } else {
        m_PrereqBuilding.Empty();
    }
}
}
namespace GameCore::Definition {
inline void BuildingPrereq::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }
}
namespace GameCore::Definition {
inline void BuildingPrereq::SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference) { m_PrereqBuildingReference = prereqBuildingReference; }
}
namespace GameCore::Definition {
inline void BuildingPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
