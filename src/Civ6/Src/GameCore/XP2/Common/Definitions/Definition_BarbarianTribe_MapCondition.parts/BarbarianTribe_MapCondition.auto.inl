#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::BarbarianTribe_MapCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BarbarianTribe_MapCondition::SetIsInvert(bool invert) {
    this->m_Invert = invert;
}
inline void GameCore::Definition::BarbarianTribe_MapCondition::SetRange(int32 range) {
    this->m_Range = range;
}
inline int32 GameCore::Definition::BarbarianTribe_MapCondition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BarbarianTribe_MapCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapCondition::GetMapConditionSetTypeHash() const {
    return m_MapConditionSetTypeHash;
}
inline int32 GameCore::Definition::BarbarianTribe_MapCondition::GetRange() const {
    return m_Range;
}
inline bool GameCore::Definition::BarbarianTribe_MapCondition::IsInvert() const {
    return m_Invert;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapCondition::GetTerrainTypeHash() const {
    return m_TerrainTypeHash;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapCondition::GetFeatureTypeHash() const {
    return m_FeatureTypeHash;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapCondition::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}

namespace GameCore::Definition {
inline void BarbarianTribe_MapCondition::SetMapConditionSetTypeReference(const GameCore::Definition::BarbarianTribe_MapConditionSet * mapConditionSetTypeReference) { m_MapConditionSetTypeReference = mapConditionSetTypeReference; }
}
namespace GameCore::Definition {
inline void BarbarianTribe_MapCondition::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe_MapCondition::GetTerrainType() const {
    return m_TerrainType.IsValid() ? m_TerrainType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe_MapCondition::GetFeatureType() const {
    return m_FeatureType.IsValid() ? m_FeatureType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe_MapCondition::GetResourceType() const {
    return m_ResourceType.IsValid() ? m_ResourceType.Get().c_str() : nullptr;
}
}
