#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::District_CitizenGreatPersonPoint::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::District_CitizenGreatPersonPoint::SetPointsPerTurn(int32 pointsPerTurn) {
    this->m_PointsPerTurn = pointsPerTurn;
}
inline int32 GameCore::Definition::District_CitizenGreatPersonPoint::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::District_CitizenGreatPersonPoint::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::District_CitizenGreatPersonPoint::GetPointsPerTurn() const {
    return m_PointsPerTurn;
}
namespace GameCore::Definition {
inline void District_CitizenGreatPersonPoint::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void District_CitizenGreatPersonPoint::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
    } else {
        m_GreatPersonClassType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void District_CitizenGreatPersonPoint::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }
}
namespace GameCore::Definition {
inline void District_CitizenGreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }
}
namespace GameCore::Definition {
inline void District_CitizenGreatPersonPoint::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::District * District_CitizenGreatPersonPoint::GetDistrictReference() const { return m_DistrictReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::GreatPersonClass * District_CitizenGreatPersonPoint::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }
}
namespace GameCore::Definition {
}
