#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacent_AppealYieldChange.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Adjacent_AppealYieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Adjacent_AppealYieldChange::SetMaximumValue(int32 maximumValue) {
    this->m_MaximumValue = maximumValue;
}
inline void GameCore::Definition::Adjacent_AppealYieldChange::SetMinimumValue(int32 minimumValue) {
    this->m_MinimumValue = minimumValue;
}
inline void GameCore::Definition::Adjacent_AppealYieldChange::SetIsUnimproved(bool unimproved) {
    this->m_Unimproved = unimproved;
}
inline void GameCore::Definition::Adjacent_AppealYieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline int32 GameCore::Definition::Adjacent_AppealYieldChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Adjacent_AppealYieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::Adjacent_AppealYieldChange::IsUnimproved() const {
    return m_Unimproved;
}
inline uint32 GameCore::Definition::Adjacent_AppealYieldChange::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}
inline int32 GameCore::Definition::Adjacent_AppealYieldChange::GetMinimumValue() const {
    return m_MinimumValue;
}
inline int32 GameCore::Definition::Adjacent_AppealYieldChange::GetMaximumValue() const {
    return m_MaximumValue;
}
inline int32 GameCore::Definition::Adjacent_AppealYieldChange::GetYieldChange() const {
    return m_YieldChange;
}
namespace GameCore::Definition {
inline void Adjacent_AppealYieldChange::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Adjacent_AppealYieldChange::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Adjacent_AppealYieldChange::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Adjacent_AppealYieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Adjacent_AppealYieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Adjacent_AppealYieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Adjacent_AppealYieldChange::GetYieldReference() const { return m_YieldReference; }
}
namespace GameCore::Definition {
}
