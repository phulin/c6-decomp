#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.parts/ResolutionEffect.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::ResolutionEffect::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::ResolutionEffect::SetResolutionEffectId(int32 resolutionEffectId) {
    this->m_ResolutionEffectId = resolutionEffectId;
}
inline void GameCore::Definition::ResolutionEffect::SetWhichEffect(int32 whichEffect) {
    this->m_WhichEffect = whichEffect;
}
inline void GameCore::Definition::ResolutionEffect::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::ResolutionEffect::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {
inline void ResolutionEffect::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * ResolutionEffect::GetModifierId() const { return m_ModifierId.c_str(); }
}
