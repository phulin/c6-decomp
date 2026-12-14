#pragma once

#include "xp2/types.hpp"
#include "GameCore/CityCulturalIdentity/Reflection/CityIdentityPressure.hpp"
#include "GameCore/CityCulturalIdentity/Reflection/GovernorIdentityPressure.hpp"
#include "GameCore/CityCulturalIdentity/Reflection/GreatWorkIdentityPressure.hpp"
#include "GameCore/CityCulturalIdentity/Reflection/PlayerIdentityPresence.hpp"
#include <EASTL/vector.h>

namespace GameCore::Cache::City {

class CulturalIdentity {
public:
    using CityIdentityPressureList = eastl::vector<GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure>;
    using GovernorIdentityPressureList = eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure>;
    using GreatWorkIdentityPressureList = eastl::vector<GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure>;
    using PlayerIdentityPresenceList = eastl::vector<GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence>;

    class Values {
    public:
        // XP2 declaration 0x2712c50
        Values();
        // XP2 declaration 0x2712d90
        CulturalIdentity::Values & operator=(const CulturalIdentity::Values &);
        // XP2 declaration 0x2712f30
        ~Values();
        GameCore::FixedPoint m_xLoyalty;  // 0x0
        GameCore::FixedPoint m_xMaxLoyalty;  // 0x4
        GameCore::FixedPoint m_xLoyaltyPerTurn;  // 0x8
        GameCore::FixedPoint m_xLoyaltyPerTurnFromIdentityPressureRatio;  // 0xc
        PlayerIdentityPresenceList m_aPlayerIdentitiesPresent;  // 0x10
        CityIdentityPressureList m_aCityIdentityPressures;  // 0x30
        GovernorIdentityPressureList m_aGovernorIdentityPressures;  // 0x50
        GreatWorkIdentityPressureList m_aGreatWorkIdentityPressures;  // 0x70
        GameCore::FixedPoint m_xIdentityPerTurnFromOwnership;  // 0x90
        GameCore::FixedPoint m_xIdentityPerTurnFromMartialLaw;  // 0x94
        GameCore::FixedPoint m_xIdentityPerTurnFromOccupation;  // 0x98
        GameCore::FixedPoint m_xIdentityPerTurnFromStarvation;  // 0x9c
        GameCore::FixedPoint m_xIdentityPerTurnFromTradeRoutes;  // 0xa0
        GameCore::FixedPoint m_xIdentityPerTurnFromGovernor;  // 0xa4
        GameCore::FixedPoint m_xIdentityPerTurnFromHappiness;  // 0xa8
        GameCore::FixedPoint m_xIdentityPerTurnFromReligion;  // 0xac
        GameCore::FixedPoint m_xIdentityPerTurnFromInfluenceTokens;  // 0xb0
        GameCore::FixedPoint m_xIdentityPerTurnFromModifiers;  // 0xb4
        GameCore::FixedPoint m_xIdentityPerTurnFromOriginalOwnership;  // 0xb8
        GameCore::FixedPoint m_xIdentityPerTurnFromOwnershipBeforeOccupation;  // 0xbc
        GameCore::FixedPoint m_xIdentityPerTurnFromFreeCities;  // 0xc0
        GameCore::FixedPoint m_xIdentityPerTurnFromCityStates;  // 0xc4
        GameCore::PlayerTypes m_ePotentialTransferPlayer;  // 0xc8
        GameCore::PlayerTypes m_eMartialLawTargetPlayer;  // 0xcc
        GameCore::IdentityConversionOutcome m_eConversionOutcome;  // 0xd0
        int m_iTurnsToConversion;  // 0xd4
        bool m_bAlwaysFullyLoyal;  // 0xd8
        GameCore::LoyaltyLevels m_eLoyaltyLevel;  // 0xdc
    };

    // XP2 declaration 0x27121b0
    CulturalIdentity(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x27121c0
    void Initialize(const GameCore::City::CulturalIdentity * pkCulturalIdentity, bool bInitailizeChildObjects);
    // XP2 declaration 0x27121d0
    // DWARF: static void Fill(const GameCore::City::CulturalIdentity * pkCulturalIdentity, GameCore::Cache::City::CulturalIdentity::Values & kValues);
    static void Fill(const GameCore::City::CulturalIdentity * pkCulturalIdentity, Values & kValues);
    // XP2 declaration 0x2712940
    void Update(const GameCore::City::CulturalIdentity * pkCulturalIdentity, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2712970
    // DWARF: static void Check(const GameCore::City::CulturalIdentity * pkCulturalIdentity, const GameCore::Cache::City::CulturalIdentity::Values & kValues);
    static void Check(const GameCore::City::CulturalIdentity * pkCulturalIdentity, const Values & kValues);
    // XP2 declaration 0x27129c0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x27129f0
    GameCore::FixedPoint GetIdentityPerTurnFromNearbyOwnedCities() const;
    // XP2 declaration 0x2712a00
    GameCore::FixedPoint GetIdentityPerTurnFromNearbyForeignCities() const;
    // XP2 declaration 0x2712a10
    GameCore::FixedPoint GetIdentityPerTurnFromNearbyOwnedGovernors() const;
    // XP2 declaration 0x2712a90
    GameCore::FixedPoint GetIdentityPerTurnFromNearbyForeignGovernors() const;
    // XP2 declaration 0x2712b10
    GameCore::FixedPoint GetIdentityPerTurnFromNearbyForeignGreatWorks() const;
    // XP2 declaration 0x2712b90
    GameCore::FixedPoint GetIdentityPerTurnFromNearbyOwnedGreatWorks() const;
    // XP2 declaration 0x2712c10
    // DWARF: const GameCore::Cache::City::CulturalIdentity::CityIdentityPressureList & GetCityIdentityPressures() const;
    const CityIdentityPressureList & GetCityIdentityPressures() const;
    // XP2 declaration 0x2712c20
    // DWARF: const GameCore::Cache::City::CulturalIdentity::GovernorIdentityPressureList & GetGovernorIdentityPressures() const;
    const GovernorIdentityPressureList & GetGovernorIdentityPressures() const;
    // XP2 declaration 0x2712c30
    // DWARF: const GameCore::Cache::City::CulturalIdentity::GreatWorkIdentityPressureList & GetGreatWorkIdentityPressures() const;
    const GreatWorkIdentityPressureList & GetGreatWorkIdentityPressures() const;
    // XP2 declaration 0x2712c40
    // DWARF: const GameCore::Cache::City::CulturalIdentity::PlayerIdentityPresenceList & GetPlayerIdentitiesInCity() const;
    const PlayerIdentityPresenceList & GetPlayerIdentitiesInCity() const;
    // XP2 declaration 0x271b240
    ~CulturalIdentity();
    const GameCore::IdentityConversionOutcome GetConversionOutcome() const;
    // XP2 declaration 0x2779570
    GameCore::FixedPoint GetLoyaltyPerTurnFromIdentityPressureRatio() const;
    // XP2 declaration 0x2779590
    GameCore::FixedPoint GetIdentityPerTurnFromGovernor() const;
    // XP2 declaration 0x27795b0
    GameCore::FixedPoint GetIdentityPerTurnFromOwnership() const;
    // XP2 declaration 0x27795d0
    GameCore::FixedPoint GetIdentityPerTurnFromOccupation() const;
    // XP2 declaration 0x27795f0
    GameCore::FixedPoint GetIdentityPerTurnFromMartialLaw() const;
    // XP2 declaration 0x2779610
    GameCore::FixedPoint GetIdentityPerTurnFromHappiness() const;
    // XP2 declaration 0x2779630
    GameCore::FixedPoint GetIdentityPerTurnFromReligion() const;
    // XP2 declaration 0x2779650
    GameCore::FixedPoint GetIdentityPerTurnFromStarvation() const;
    // XP2 declaration 0x2779670
    GameCore::FixedPoint GetIdentityPerTurnFromTradeRoutes() const;
    // XP2 declaration 0x2779690
    GameCore::FixedPoint GetIdentityPerTurnFromInfluenceTokens() const;
    // XP2 declaration 0x27796b0
    GameCore::FixedPoint GetIdentityPerTurnFromModifiers() const;
    // XP2 declaration 0x27796e0
    GameCore::FixedPoint GetIdentityPerTurnFromOriginalOwnership() const;
    // XP2 declaration 0x2779700
    GameCore::FixedPoint GetIdentityPerTurnFromOwnershipBeforeOccupation() const;
    // XP2 declaration 0x2779720
    GameCore::FixedPoint GetIdentityPerTurnFromFreeCities() const;
    // XP2 declaration 0x2779740
    GameCore::FixedPoint GetIdentityPerTurnFromCityStates() const;
    bool IsAlwaysFullyLoyal() const;
    // XP2 declaration 0x2779850
    GameCore::FixedPoint GetMaxLoyalty() const;
    // XP2 declaration 0x27798f0
    GameCore::FixedPoint GetLoyalty() const;
    // XP2 declaration 0x2779930
    GameCore::FixedPoint GetLoyaltyPerTurn() const;
    GameCore::PlayerTypes GetPotentialTransferPlayer() const;
    const int GetTurnsToConversion() const;
    // XP2 declaration 0x2779b20
    GameCore::LoyaltyLevels GetLoyaltyLevel() const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};


} // namespace GameCore::Cache::City
