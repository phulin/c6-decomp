#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class CulturalIdentity {
public:
    // XP2 declaration 0x2a6c060
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2b341e0
    ~CulturalIdentity();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::CulturalIdentity>"> m_syncArchive;  // 0x0
    xp2::Type<"FAutoVariable<int, GameCore::Player::CulturalIdentity>"> m_iExtraCapitalPressureRadius;  // 0x98
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::CulturalIdentity>"> m_xIdentityPerTurnForDomesticTradeRouteOrigin;  // 0xb0
    xp2::Type<"FAutoVariable<int, GameCore::Player::CulturalIdentity>"> m_iMartialLawModifier;  // 0xc8
    xp2::Type<"FAutoVariable<int, GameCore::Player::CulturalIdentity>"> m_iPostCombatForeignLoyalty;  // 0xe0
    xp2::Type<"FAutoVariable<int, GameCore::Player::CulturalIdentity>"> m_iPostCombatLocalLoyalty;  // 0xf8
    xp2::Type<"FAutoVariable<int, GameCore::Player::CulturalIdentity>"> m_iAdditionalGoldenAgePostCombatLoyalty;  // 0x110
    xp2::Type<"FAutoVariable<int, GameCore::Player::CulturalIdentity>"> m_iPostPillageForeignLoyalty;  // 0x128
    xp2::Type<"FAutoVariable<int, GameCore::Player::CulturalIdentity>"> m_iPostPillageLocalLoyalty;  // 0x140
    xp2::Type<"FAutoVariable<int, GameCore::Player::CulturalIdentity>"> m_iGetSkipFreeCityStep;  // 0x158
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::CulturalIdentity>"> m_xForeignIdentityPerTurnFromNearbyGreatWorks;  // 0x170
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::CulturalIdentity>"> m_xDomesticIdentityPerTurnFromNearbyGreatWorks;  // 0x188
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::CulturalIdentity>"> m_xForeignIdentityPerTurnFromNearbyWonders;  // 0x1a0
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::CulturalIdentity>"> m_xDomesticIdentityPerTurnFromNearbyWonders;  // 0x1b8
    xp2::Type<"FAutoVariable<int, GameCore::Player::CulturalIdentity>"> m_iAlwaysLoyalCoastalHomeContinentCount;  // 0x1d0
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pkPlayer;  // 0x1e8
};

} // namespace xp2::GameCore::Player
