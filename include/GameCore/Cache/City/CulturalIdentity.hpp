#pragma once

#include "xp2/types.hpp"
#include "GameCore/CityCulturalIdentity/Reflection/CityIdentityPressure.hpp"
#include "GameCore/CityCulturalIdentity/Reflection/GovernorIdentityPressure.hpp"
#include "GameCore/CityCulturalIdentity/Reflection/GreatWorkIdentityPressure.hpp"
#include "GameCore/CityCulturalIdentity/Reflection/PlayerIdentityPresence.hpp"
#include <EASTL/vector.h>

namespace c6::identity { struct Context; }

namespace GameCore::Cache::City {

// Implicit special members.
// Linux XP2 RVA 0x271b240
class CulturalIdentity {
public:
    using CityIdentityPressureList = eastl::vector<GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure>;
    using GovernorIdentityPressureList = eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure>;
    using GreatWorkIdentityPressureList = eastl::vector<GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure>;
    using PlayerIdentityPresenceList = eastl::vector<GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence>;
    // Implicit special members.
    // Linux XP2 RVA 0x2712c50 0x2712d90 0x2712f30
    class Values {
    public:
        c6::FixedPointT<8> m_xLoyalty;  // 0x0
        c6::FixedPointT<8> m_xMaxLoyalty;  // 0x4
        c6::FixedPointT<8> m_xLoyaltyPerTurn;  // 0x8
        c6::FixedPointT<8> m_xLoyaltyPerTurnFromIdentityPressureRatio;  // 0xc
        PlayerIdentityPresenceList m_aPlayerIdentitiesPresent;  // 0x10
        CityIdentityPressureList m_aCityIdentityPressures;  // 0x30
        GovernorIdentityPressureList m_aGovernorIdentityPressures;  // 0x50
        GreatWorkIdentityPressureList m_aGreatWorkIdentityPressures;  // 0x70
        c6::FixedPointT<8> m_xIdentityPerTurnFromOwnership;  // 0x90
        c6::FixedPointT<8> m_xIdentityPerTurnFromMartialLaw;  // 0x94
        c6::FixedPointT<8> m_xIdentityPerTurnFromOccupation;  // 0x98
        c6::FixedPointT<8> m_xIdentityPerTurnFromStarvation;  // 0x9c
        c6::FixedPointT<8> m_xIdentityPerTurnFromTradeRoutes;  // 0xa0
        c6::FixedPointT<8> m_xIdentityPerTurnFromGovernor;  // 0xa4
        c6::FixedPointT<8> m_xIdentityPerTurnFromHappiness;  // 0xa8
        c6::FixedPointT<8> m_xIdentityPerTurnFromReligion;  // 0xac
        c6::FixedPointT<8> m_xIdentityPerTurnFromInfluenceTokens;  // 0xb0
        c6::FixedPointT<8> m_xIdentityPerTurnFromModifiers;  // 0xb4
        c6::FixedPointT<8> m_xIdentityPerTurnFromOriginalOwnership;  // 0xb8
        c6::FixedPointT<8> m_xIdentityPerTurnFromOwnershipBeforeOccupation;  // 0xbc
        c6::FixedPointT<8> m_xIdentityPerTurnFromFreeCities;  // 0xc0
        c6::FixedPointT<8> m_xIdentityPerTurnFromCityStates;  // 0xc4
        GameCore::PlayerTypes m_ePotentialTransferPlayer;  // 0xc8
        GameCore::PlayerTypes m_eMartialLawTargetPlayer;  // 0xcc
        GameCore::IdentityConversionOutcome m_eConversionOutcome;  // 0xd0
        int m_iTurnsToConversion;  // 0xd4
        bool m_bAlwaysFullyLoyal;  // 0xd8
        GameCore::LoyaltyLevels m_eLoyaltyLevel;  // 0xdc
    };
    CulturalIdentity(GameCore::Cache::City::Instance * pkParent);
    void Initialize(const GameCore::City::CulturalIdentity * pkCulturalIdentity, bool bInitailizeChildObjects,
        const c6::identity::Context& world);
    // DWARF: static void Fill(const GameCore::City::CulturalIdentity * pkCulturalIdentity, GameCore::Cache::City::CulturalIdentity::Values & kValues);
    static void Fill(const GameCore::City::CulturalIdentity * pkCulturalIdentity, Values & kValues,
        const c6::identity::Context& world);
    void Update(const GameCore::City::CulturalIdentity * pkCulturalIdentity, bool bUpdateChildObjects, bool bSyncCheck,
        const c6::identity::Context& world);
    // DWARF: static void Check(const GameCore::City::CulturalIdentity * pkCulturalIdentity, const GameCore::Cache::City::CulturalIdentity::Values & kValues);
    static void Check(const GameCore::City::CulturalIdentity * pkCulturalIdentity, const Values & kValues,
        const c6::identity::Context& world);
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    GameCore::Cache::City::Instance * GetCity() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromNearbyOwnedCities() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromNearbyForeignCities() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromNearbyOwnedGovernors() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromNearbyForeignGovernors() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromNearbyForeignGreatWorks() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromNearbyOwnedGreatWorks() const;
    // DWARF: const GameCore::Cache::City::CulturalIdentity::CityIdentityPressureList & GetCityIdentityPressures() const;
    const CityIdentityPressureList & GetCityIdentityPressures() const;
    // DWARF: const GameCore::Cache::City::CulturalIdentity::GovernorIdentityPressureList & GetGovernorIdentityPressures() const;
    const GovernorIdentityPressureList & GetGovernorIdentityPressures() const;
    // DWARF: const GameCore::Cache::City::CulturalIdentity::GreatWorkIdentityPressureList & GetGreatWorkIdentityPressures() const;
    const GreatWorkIdentityPressureList & GetGreatWorkIdentityPressures() const;
    // DWARF: const GameCore::Cache::City::CulturalIdentity::PlayerIdentityPresenceList & GetPlayerIdentitiesInCity() const;
    const PlayerIdentityPresenceList & GetPlayerIdentitiesInCity() const;
    const GameCore::IdentityConversionOutcome GetConversionOutcome() const;
    c6::FixedPointT<8> GetLoyaltyPerTurnFromIdentityPressureRatio() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromGovernor() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromOwnership() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromOccupation() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromMartialLaw() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromHappiness() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromReligion() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromStarvation() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromTradeRoutes() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromInfluenceTokens() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromModifiers() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromOriginalOwnership() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromOwnershipBeforeOccupation() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromFreeCities() const;
    c6::FixedPointT<8> GetIdentityPerTurnFromCityStates() const;
    bool IsAlwaysFullyLoyal() const;
    c6::FixedPointT<8> GetMaxLoyalty() const;
    c6::FixedPointT<8> GetLoyalty() const;
    c6::FixedPointT<8> GetLoyaltyPerTurn() const;
    GameCore::PlayerTypes GetPotentialTransferPlayer() const;
    const int GetTurnsToConversion() const;
    GameCore::LoyaltyLevels GetLoyaltyLevel() const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};


} // namespace GameCore::Cache::City
