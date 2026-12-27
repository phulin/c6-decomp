#pragma once
#include "GameCore/Definition/AllianceEffect.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::AllianceEffect::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AllianceEffect::SetLevelRequirement(int32 levelRequirement) {
    this->m_LevelRequirement = levelRequirement;
}
inline void GameCore::Definition::AllianceEffect::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void AllianceEffect::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline AllianceEffect::~AllianceEffect() = default;
}
