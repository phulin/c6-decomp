#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_UnitMovement.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Feature_UnitMovement::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Feature_UnitMovement::SetIsAllowDestination(bool allowDestination) {
    this->m_AllowDestination = allowDestination;
}
inline void GameCore::Definition::Feature_UnitMovement::SetIsAllowPassthrough(bool allowPassthrough) {
    this->m_AllowPassthrough = allowPassthrough;
}
inline int32 GameCore::Definition::Feature_UnitMovement::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Feature_UnitMovement::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Feature_UnitMovement::GetTypeHash() const {
    return m_FeatureTypeHash;
}
namespace GameCore::Definition {
inline void Feature_UnitMovement::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Feature_UnitMovement::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline bool Feature_UnitMovement::IsAllowDestination() const {
    return m_AllowDestination;
}
}
namespace GameCore::Definition {
inline bool Feature_UnitMovement::IsAllowPassthrough() const {
    return m_AllowPassthrough;
}
}
