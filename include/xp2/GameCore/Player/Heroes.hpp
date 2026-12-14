#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Heroes {
public:
    // XP2 declaration 0x265b010
    GameCore::Player::HeroDiscoveryWeightArray GetDiscoveryOrder() const;
    // XP2 declaration 0x269b610
    Heroes(GameCore::Player::Instance * pkParent);
    // XP2 declaration 0x269b910
    ~Heroes();
    // XP2 declaration 0x269b9a0
    void Initialize(GameCore::Player::Instance * pkPlayer);
private:
    // XP2 declaration 0x269bb90
    void SubscribeToSignals();
public:
    // XP2 declaration 0x269bdb0
    void Uninitialize();
private:
    // XP2 declaration 0x269be30
    void UnsubscribeFromSignals();
public:
    // XP2 declaration 0x269c3c0
    String::Basic DiscoveryOrderToString() const;
    // XP2 declaration 0x269cad0
    bool AIAttemptDiscoverHero();
    // XP2 declaration 0x269cf90
    GameCore::HeroClassTypes InfluenceCityStateAttemptDiscoverHero(GameCore::Player::Instance * pkToPlayer, bool bForce);
    // XP2 declaration 0x269d7f0
    bool CanAIClaimHeroNow(GameCore::HeroClassTypes eHeroClassType) const;
private:
    // XP2 declaration 0x269da30
    void OnPlayerInitialized(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x269da70
    void OnPlayerPropertyChanged(const GameCore::Player::Instance * pkPlayer, unsigned int uiKey, int iDelta);
    // XP2 declaration 0x269dc40
    void OnCityPropertyChanged(const GameCore::City::Instance * pkCity, unsigned int uiKey, int iDelta);
    // XP2 declaration 0x269de80
    void OnBuildingConstructed(GameCore::City::Instance * pkCity, GameCore::BuildingTypes eBuilding, int iPlotIndex, bool bOriginalConstruction);
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Heroes>"> m_syncArchive;  // 0x0
    GameCore::Player::Instance * m_pkParent;  // 0x98
    xp2::Type<"FAutoVariable<int, GameCore::Player::Heroes>"> m_iGoodyHutDiscoveryChance;  // 0xa0
    xp2::Type<"FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Heroes>"> m_abHeroesDiscovered;  // 0xb8
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>"> m_aiPlayerInfluenceChances;  // 0xe8
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>"> m_aiPlayerSuzerainCount;  // 0x118
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>, GameCore::Player::Heroes>"> m_aeHeroDiscoveryOrder;  // 0x148
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::HeroClaimData, eastl::allocator>, GameCore::Player::Heroes>"> m_aeHeroClaims;  // 0x178
    xp2::Type<"GameCore::Message::Handle"> m_kOnPlayerInitialized;  // 0x1a8
    xp2::Type<"GameCore::Message::Handle"> m_kOnPlayerPropertyChanged;  // 0x1b8
    xp2::Type<"GameCore::Message::Handle"> m_kOnCityPropertyChanged;  // 0x1c8
    xp2::Type<"GameCore::Message::Handle"> m_kOnBuildingConstructed;  // 0x1d8
    GameCore::ProjectTypes m_eDiscoverHeroProject;  // 0x1e8
};

} // namespace xp2::GameCore::Player
