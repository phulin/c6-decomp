#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline int32 GameCore::Definition::Feature_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}
inline void GameCore::Definition::Feature_YieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Feature_YieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline int32 GameCore::Definition::Feature_YieldChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Feature_YieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Feature_YieldChange::GetFeatureTypeHash() const {
    return m_FeatureTypeHash;
}
inline uint32 GameCore::Definition::Feature_YieldChange::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Feature_YieldChange::GetYieldReference() const { return m_YieldReference; }
}
namespace GameCore::Definition {
inline void Feature_YieldChange::SetFeatureType(const char * featureType) {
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
inline void Feature_YieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Feature_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Feature_YieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
