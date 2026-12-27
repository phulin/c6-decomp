#pragma once
#include "GameCore/Definition/RandomEvent_Feature.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::RandomEvent_Feature::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_Feature::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomEvent_Feature::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}
inline uint32 GameCore::Definition::RandomEvent_Feature::GetFeatureTypeHash() const {
    return m_FeatureTypeHash;
}
namespace GameCore::Definition {
inline void RandomEvent_Feature::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline RandomEvent_Feature::~RandomEvent_Feature() = default;
}
