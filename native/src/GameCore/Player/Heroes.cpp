#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Heroes.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x265b010
GameCore::Player::HeroDiscoveryWeightArray Heroes::GetDiscoveryOrder() const {
    return m_aeHeroDiscoveryOrder.get();
}

// Linux XP2 RVA 0x269be30
void Heroes::UnsubscribeFromSignals() {
    m_kOnPlayerInitialized.Unsubscribe();
    m_kOnPlayerPropertyChanged.Unsubscribe();
    m_kOnCityPropertyChanged.Unsubscribe();
    m_kOnBuildingConstructed.Unsubscribe();
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x269be70
void GameCore::Player::Heroes::DoTurn() {}

namespace GameCore::Player {

// Linux XP2 RVA 0x269bb60
bool Heroes::IsAllowedToUse() const {
    return Game::HeroesManager::Get().IsAllowedToUse(m_pkParent->GetID());
}

// Linux XP2 RVA 0x269c320
bool Heroes::CanDiscoverHeroes() const {
    return IsAllowedToUse() && m_aeHeroDiscoveryOrder.get().size() != 0;
}

// Linux XP2 RVA 0x269da30
void Heroes::OnPlayerInitialized(GameCore::Player::Instance * pkPlayer) {
    if (pkPlayer && pkPlayer == m_pkParent && IsAllowedToUse() &&
        m_aeHeroDiscoveryOrder.get().size() == 0)
        RebuildHeroDiscoveryOrder();
}

// Linux XP2 RVA 0x269c290
void Heroes::RefreshHeroDiscoveryProject() {
    if (m_eDiscoverHeroProject == ProjectTypes::NO_PROJECT) return;
    if (!CanDiscoverHeroes()) {
        Context::Globals::EditPlayer(m_pkParent->GetID()).RemoveSpecialAllowedProject(m_eDiscoverHeroProject);
    } else if (!Context::Globals::GetPlayer(m_pkParent->GetID()).GetSpecialAllowedProject(m_eDiscoverHeroProject)) {
        Context::Globals::EditPlayer(m_pkParent->GetID()).AddSpecialAllowedProject(m_eDiscoverHeroProject);
    }
}

// Linux XP2 RVA 0x269bdb0
void Heroes::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    m_abHeroesDiscovered.edit().clear();
    m_aiPlayerInfluenceChances.edit().clear();
    m_aiPlayerSuzerainCount.edit().clear();
    m_aeHeroDiscoveryOrder.edit().clear();
    m_aeHeroClaims.edit().clear();
    UnsubscribeFromSignals();
}

} // namespace GameCore::Player
