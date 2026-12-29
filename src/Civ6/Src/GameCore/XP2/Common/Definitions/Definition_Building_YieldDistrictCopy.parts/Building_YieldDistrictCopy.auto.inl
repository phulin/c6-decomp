#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Building_YieldDistrictCopy::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Building_YieldDistrictCopy::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Building_YieldDistrictCopy::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Building_YieldDistrictCopy::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
    } else {
        m_BuildingType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Building_YieldDistrictCopy::SetNewYieldType(const char * newYieldType) {
    if (newYieldType) {
        m_NewYieldType = newYieldType;
    } else {
        m_NewYieldType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Building_YieldDistrictCopy::SetOldYieldType(const char * oldYieldType) {
    if (oldYieldType) {
        m_OldYieldType = oldYieldType;
    } else {
        m_OldYieldType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Building_YieldDistrictCopy::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }
}
namespace GameCore::Definition {
inline void Building_YieldDistrictCopy::SetNewYieldTypeReference(const GameCore::Definition::Yield * newYieldTypeReference) { m_NewYieldTypeReference = newYieldTypeReference; }
}
namespace GameCore::Definition {
inline void Building_YieldDistrictCopy::SetOldYieldTypeReference(const GameCore::Definition::Yield * oldYieldTypeReference) { m_OldYieldTypeReference = oldYieldTypeReference; }
}
namespace GameCore::Definition {
inline void Building_YieldDistrictCopy::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Building_YieldDistrictCopy::GetOldYieldTypeReference() const { return m_OldYieldTypeReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Building_YieldDistrictCopy::GetNewYieldTypeReference() const { return m_NewYieldTypeReference; }
}
namespace GameCore::Definition {
}
