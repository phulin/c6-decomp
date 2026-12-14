#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class CulturalIdentity {
public:
    // XP2 declaration 0x20a12f0
    const GameCore::IdentityConversionOutcome GetConversionOutcome() const;
    // XP2 declaration 0x27132a0
    const int GetTurnsToConversion() const;
    // XP2 declaration 0x2873560
    void HandleLogging(String::Basic sEventType);
    // XP2 declaration 0x28777d0
    GameCore::FixedPoint GetAccumulatedIdentityPercent(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2877ee0
    String::Basic GetLogIdentity(unsigned int iIndex);
    // XP2 declaration 0x2877f70
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    xp2::Type<"const uint"> CULTURAL_IDENTITY_LOGGING;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::City::CulturalIdentity>"> m_syncArchive;  // 0x0
    GameCore::City::Instance * m_pCity;  // 0x98
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::City::CulturalIdentity>"> m_xLoyalty;  // 0xa0
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::City::CulturalIdentity>"> m_xLastLoyaltyChange;  // 0xb8
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::City::PlayerIdentityPresence, eastl::allocator>, GameCore::City::CulturalIdentity>"> m_aIdentitiesPresent;  // 0xd0
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::City::CulturalIdentity>"> m_xIdentityPressureFromAges;  // 0x100
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::City::CulturalIdentity>"> m_xIdentityPressureFromGovernorOnDomestic;  // 0x118
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::City::CulturalIdentity>"> m_xIdentityPressureFromGovernorOnForeign;  // 0x130
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::City::CulturalIdentity>"> m_xIdentityPressureFromModifiers;  // 0x148
    xp2::Type<"FAutoVariable<int, GameCore::City::CulturalIdentity>"> m_iTurnLastNotifiedLosingCulturalIdentity;  // 0x160
    xp2::Type<"FAutoVariable<GameCore::PlayerTypes, GameCore::City::CulturalIdentity>"> m_eTransferTo;  // 0x178
    xp2::Type<"FAutoVariable<GameCore::PlayerTypes, GameCore::City::CulturalIdentity>"> m_eMartialLawTarget;  // 0x190
    xp2::Type<"FAutoVariable<int, GameCore::City::CulturalIdentity>"> m_iAlwaysLoyalFlagCount;  // 0x1a8
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::City::CulturalIdentity>"> m_xIdentityPerTurnFromModifiers;  // 0x1c0
    xp2::Type<"FAutoVariable<GameCore::LoyaltyLevels, GameCore::City::CulturalIdentity>"> m_eLoyaltyLevel;  // 0x1d8
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::City::CulturalIdentity>"> m_xExtraIdentityPerTurnPerCitizen;  // 0x1f0
    GameCore::IdentityConversionOutcome m_eConversionOutcome;  // 0x208
    int m_iTurnsToConversion;  // 0x20c
};

} // namespace xp2::GameCore::City
