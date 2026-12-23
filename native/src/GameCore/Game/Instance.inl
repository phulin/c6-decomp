#pragma once

#include "GameCore/Game/Instance.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::Game {

// Linux XP2 RVA 0x24212c0
inline ::Data::TypedVariantMap& Instance::EditDynamicProperties() {
    return m_kProperties.edit();
}

// Linux XP2 RVA 0x28e8af0
inline GameCore::Random & Instance::GetSyncRandom() {
    return m_kSyncRandom.edit();
}

// Linux XP2 RVA 0x2662460
inline GameCore::Random & Instance::EditSyncRandom() {
    return m_kSyncRandom.edit();
}

// Linux XP2 RVA 0x1fcc330
inline GameCore::AI::GlobalAi & Instance::GetGlobalAi() {
    return *m_pkGlobalAi;
}

} // namespace GameCore::Game
