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
