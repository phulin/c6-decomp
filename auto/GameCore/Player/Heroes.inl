#pragma once
#include "GameCore/Player/Heroes.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Units/Shared/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
namespace GameCore::Player {
inline GameCore::HeroClassTypes Heroes::GetNextHeroClassDiscovery() const {
    if (!IsAllowedToUse()) return static_cast<GameCore::HeroClassTypes>(-1);
    const auto& order = m_aeHeroDiscoveryOrder.get();
    if (order.size() == 0) return static_cast<GameCore::HeroClassTypes>(-1);
    GameCore::HeroClassTypes eNextHero = static_cast<GameCore::HeroClassTypes>(-1);
    for (const auto& entry : order) {
        eNextHero = entry.m_eHeroClass != static_cast<GameCore::HeroClassTypes>(-1)
            ? entry.m_eHeroClass : eNextHero;
        if (entry.m_eHeroClass != static_cast<GameCore::HeroClassTypes>(-1)) break;
    }
    return eNextHero;
}
}
namespace GameCore::Player {
inline void Heroes::SetHeroLastAppearanceEra(GameCore::HeroClassTypes eHeroClassType,
                                     GameCore::EraTypes eEraType) {
    auto& claims = m_aeHeroClaims.edit();
    for (auto& claim : claims) {
        if (claim.m_eHeroClass == eHeroClassType) {
            claim.m_eLastAppearanceEra = eEraType;
            break;
        }
    }
}
}
namespace GameCore::Player {
inline GameCore::EraTypes Heroes::GetHeroLastAppearanceEra(GameCore::HeroClassTypes eHeroClassType) const {
    const auto& claims = m_aeHeroClaims.get();
    for (const auto& claim : claims) {
        if (claim.m_eHeroClass == eHeroClassType) return claim.m_eLastAppearanceEra;
    }
    return static_cast<GameCore::EraTypes>(-1);
}
}
namespace GameCore::Player {
inline GameCore::Player::HeroDiscoveryWeightArray Heroes::GetDiscoveryOrder() const {
    return m_aeHeroDiscoveryOrder.get();
}
}
inline void GameCore::Player::Heroes::DoTurn() {}
namespace GameCore::Player {
inline bool Heroes::CanDiscoverHeroes() const {
    return IsAllowedToUse() && m_aeHeroDiscoveryOrder.get().size() != 0;
}
}
namespace GameCore::Player {
inline void Heroes::OnPlayerInitialized(GameCore::Player::Instance * pkPlayer) {
    if (pkPlayer && pkPlayer == m_pkParent && IsAllowedToUse() &&
        m_aeHeroDiscoveryOrder.get().size() == 0)
        RebuildHeroDiscoveryOrder();
}
}
namespace GameCore::Player {
inline void Heroes::RefreshHeroDiscoveryProject() {
    if (m_eDiscoverHeroProject == ProjectTypes::NO_PROJECT) return;
    if (!CanDiscoverHeroes()) {
        Context::Globals::EditPlayer(m_pkParent->GetID()).RemoveSpecialAllowedProject(m_eDiscoverHeroProject);
    } else if (!Context::Globals::GetPlayer(m_pkParent->GetID()).GetSpecialAllowedProject(m_eDiscoverHeroProject)) {
        Context::Globals::EditPlayer(m_pkParent->GetID()).AddSpecialAllowedProject(m_eDiscoverHeroProject);
    }
}
}
