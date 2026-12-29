#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline int32 GameCore::Definition::Building_GreatPersonPoint::GetPointsPerTurn() const {
    return m_PointsPerTurn;
}
inline void GameCore::Definition::Building_GreatPersonPoint::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building_GreatPersonPoint::SetPointsPerTurn(int32 pointsPerTurn) {
    this->m_PointsPerTurn = pointsPerTurn;
}
inline int32 GameCore::Definition::Building_GreatPersonPoint::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Building_GreatPersonPoint::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::GreatPersonClass * Building_GreatPersonPoint::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }
}
namespace GameCore::Definition {
inline void Building_GreatPersonPoint::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
    } else {
        m_BuildingType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Building_GreatPersonPoint::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
    } else {
        m_GreatPersonClassType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Building_GreatPersonPoint::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }
}
namespace GameCore::Definition {
inline void Building_GreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }
}
namespace GameCore::Definition {
inline void Building_GreatPersonPoint::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Building * Building_GreatPersonPoint::GetBuildingReference() const { return m_BuildingReference; }
}
namespace GameCore::Definition {
}
