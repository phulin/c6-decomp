#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
inline void GameCore::Definition::Unit_BuildingPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Unit_BuildingPrereq::SetNumSupported(int32 numSupported) {
    this->m_NumSupported = numSupported;
}
inline void GameCore::Definition::Unit_BuildingPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Unit_BuildingPrereq::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline int32 GameCore::Definition::Unit_BuildingPrereq::GetNumSupported() const {
    return m_NumSupported;
}
namespace GameCore::Definition {
inline void Unit_BuildingPrereq::SetPrereqBuilding(const char * prereqBuilding) {
    if (prereqBuilding) {
        m_PrereqBuilding = prereqBuilding;
    } else {
        m_PrereqBuilding.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Unit_BuildingPrereq::SetUnit(const char * unit) {
    if (unit) {
        m_Unit = unit;
    } else {
        m_Unit.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Unit_BuildingPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void Unit_BuildingPrereq::SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference) { m_PrereqBuildingReference = prereqBuildingReference; }
}
namespace GameCore::Definition {
inline void Unit_BuildingPrereq::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Building * Unit_BuildingPrereq::GetPrereqBuildingReference() const { return m_PrereqBuildingReference; }
}
namespace GameCore::Definition {
}
