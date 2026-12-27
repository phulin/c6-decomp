#pragma once
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Feature_Remove::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Feature_Remove::SetYield(int32 yield) {
    this->m_Yield = yield;
}
inline int32 GameCore::Definition::Feature_Remove::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Feature_Remove::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Feature_Remove::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
    } else {
        m_FeatureType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Feature_Remove::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Feature_Remove::SetFeatureReference(const GameCore::Definition::Feature * featureReference) { m_FeatureReference = featureReference; }
}
namespace GameCore::Definition {
inline void Feature_Remove::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Feature_Remove::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline Feature_Remove::~Feature_Remove() = default;
}
