#pragma once

#include "GameCore/Player/Instance.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fcca90
inline GameCore::AI::Control::Manager & Instance::GetAiControlManager() {
    return *m_pkAiControlManager;
}

// Linux XP2 RVA 0x2421870
inline ::Data::TypedVariantMap& Instance::EditDynamicProperties() {
    return m_kProperties.edit();
}

// Linux XP2 RVA 0x1fe58f0
inline const GameCore::AI::Control::Manager & Instance::GetAiControlManager() const {
    return *m_pkAiControlManager;
}

// Linux XP2 RVA 0x21269d0
inline const GameCore::AI::InfluenceMap & Instance::GetInfluenceMap() const {
    return *m_pkInfluenceMap;
}

// Linux XP2 RVA 0x1fccc70
inline const GameCore::Player::Units & Instance::GetUnits() const {
    return *m_pkUnits;
}

// Linux XP2 RVA 0x1fccc20
inline const GameCore::Player::Cities & Instance::GetCities() const {
    return *m_pkCities;
}

// Linux XP2 RVA 0x27a30a0
inline const GameCore::Player::NameManager & Instance::GetNameManager() const {
    return *m_pkNameManager;
}

// Linux XP2 RVA 0x1fe5670
inline const GameCore::Player::Diplomacy & Instance::GetDiplomacy() const {
    return *m_pkDiplomacy;
}

} // namespace GameCore::Player
