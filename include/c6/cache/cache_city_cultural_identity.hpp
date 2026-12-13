#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::City::CulturalIdentity
namespace GameCore::Cache::City {
class CulturalIdentity {
public:
    // XP2 declaration 0x271b240
    ~CulturalIdentity();
private:
    using PlayerIdentityPresenceList = eastl::vector<GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence, eastl::allocator>;
    using CityIdentityPressureList = eastl::vector<GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure, eastl::allocator>;
    using GovernorIdentityPressureList = eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure, eastl::allocator>;
    using GreatWorkIdentityPressureList = eastl::vector<GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure, eastl::allocator>;
    struct Values;
public:
    // XP2 declaration 0x27121b0
    CulturalIdentity(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x27121c0
    void Initialize(const GameCore::City::CulturalIdentity * pkCulturalIdentity, bool bInitailizeChildObjects);
    // XP2 declaration 0x2712940
    void Update(const GameCore::City::CulturalIdentity * pkCulturalIdentity, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27129c0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    // XP2 declaration 0x27129e0
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x27798f0
    GameCore::FixedPoint GetLoyalty() const;
    // XP2 declaration 0x2779850
    GameCore::FixedPoint GetMaxLoyalty() const;
    // XP2 declaration 0x2779930
    GameCore::FixedPoint GetLoyaltyPerTurn() const;
    // XP2 declaration 0x2779570
    GameCore::FixedPoint GetLoyaltyPerTurnFromIdentityPressureRatio() const;
    // XP2 declaration 0x27795b0
    GameCore::FixedPoint GetIdentityPerTurnFromOwnership() const;
    // XP2 declaration 0x27795f0
    GameCore::FixedPoint GetIdentityPerTurnFromMartialLaw() const;
    // XP2 declaration 0x27795d0
    GameCore::FixedPoint GetIdentityPerTurnFromOccupation() const;
    // XP2 declaration 0x2779650
    GameCore::FixedPoint GetIdentityPerTurnFromStarvation() const;
    // XP2 declaration 0x2779670
    GameCore::FixedPoint GetIdentityPerTurnFromTradeRoutes() const;
    // XP2 declaration 0x2779590
    GameCore::FixedPoint GetIdentityPerTurnFromGovernor() const;
    // XP2 declaration 0x2779610
    GameCore::FixedPoint GetIdentityPerTurnFromHappiness() const;
    // XP2 declaration 0x2779630
    GameCore::FixedPoint GetIdentityPerTurnFromReligion() const;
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
    // XP2 declaration 0x27129f0
    GameCore::FixedPoint GetIdentityPerTurnFromNearbyOwnedCities() const;
    // XP2 declaration 0x2712a00
    GameCore::FixedPoint GetIdentityPerTurnFromNearbyForeignCities() const;
    // XP2 declaration 0x2712a10
    GameCore::FixedPoint GetIdentityPerTurnFromNearbyOwnedGovernors() const;
    // XP2 declaration 0x2712b90
    GameCore::FixedPoint GetIdentityPerTurnFromNearbyOwnedGreatWorks() const;
    // XP2 declaration 0x2712a90
    GameCore::FixedPoint GetIdentityPerTurnFromNearbyForeignGovernors() const;
    // XP2 declaration 0x2712b10
    GameCore::FixedPoint GetIdentityPerTurnFromNearbyForeignGreatWorks() const;
    // XP2 declaration 0x2712c10
    const GameCore::Cache::City::CulturalIdentity::CityIdentityPressureList & GetCityIdentityPressures() const;
    // XP2 declaration 0x2712c20
    const GameCore::Cache::City::CulturalIdentity::GovernorIdentityPressureList & GetGovernorIdentityPressures() const;
    // XP2 declaration 0x2712c30
    const GameCore::Cache::City::CulturalIdentity::GreatWorkIdentityPressureList & GetGreatWorkIdentityPressures() const;
    // XP2 declaration 0x2712c40
    const GameCore::Cache::City::CulturalIdentity::PlayerIdentityPresenceList & GetPlayerIdentitiesInCity() const;
    // XP2 declaration 0x27799a0
    GameCore::PlayerTypes GetPotentialTransferPlayer() const;
    // No separate body
    GameCore::PlayerTypes GetMartialLawTargetPlayer() const;
    // XP2 declaration 0x2779510
    const GameCore::IdentityConversionOutcome GetConversionOutcome() const;
    // XP2 declaration 0x2779a60
    const int GetTurnsToConversion() const;
    // XP2 declaration 0x2779840
    bool IsAlwaysFullyLoyal() const;
    // XP2 declaration 0x2779b20
    GameCore::LoyaltyLevels GetLoyaltyLevel() const;
    // XP2 declaration 0x27121d0
    static void Fill(const GameCore::City::CulturalIdentity * pkCulturalIdentity, GameCore::Cache::City::CulturalIdentity::Values & kValues);
    // XP2 declaration 0x2712970
    static void Check(const GameCore::City::CulturalIdentity * pkCulturalIdentity, const GameCore::Cache::City::CulturalIdentity::Values & kValues);
protected:
    GameCore::Cache::City::Instance * m_pkParent;  // offset 0x0
    GameCore::Cache::City::CulturalIdentity::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::CulturalIdentity::Values
namespace GameCore::Cache::City {
struct CulturalIdentity::Values {
public:
    // XP2 declaration 0x2712c50
    Values();
    // XP2 declaration 0x2712d90
    GameCore::Cache::City::CulturalIdentity::Values & operator=(const GameCore::Cache::City::CulturalIdentity::Values &);
    // XP2 declaration 0x2712f30
    ~Values();
    GameCore::FixedPoint m_xLoyalty;  // offset 0x0
    GameCore::FixedPoint m_xMaxLoyalty;  // offset 0x4
    GameCore::FixedPoint m_xLoyaltyPerTurn;  // offset 0x8
    GameCore::FixedPoint m_xLoyaltyPerTurnFromIdentityPressureRatio;  // offset 0xc
    GameCore::Cache::City::CulturalIdentity::PlayerIdentityPresenceList m_aPlayerIdentitiesPresent;  // offset 0x10
    GameCore::Cache::City::CulturalIdentity::CityIdentityPressureList m_aCityIdentityPressures;  // offset 0x30
    GameCore::Cache::City::CulturalIdentity::GovernorIdentityPressureList m_aGovernorIdentityPressures;  // offset 0x50
    GameCore::Cache::City::CulturalIdentity::GreatWorkIdentityPressureList m_aGreatWorkIdentityPressures;  // offset 0x70
    GameCore::FixedPoint m_xIdentityPerTurnFromOwnership;  // offset 0x90
    GameCore::FixedPoint m_xIdentityPerTurnFromMartialLaw;  // offset 0x94
    GameCore::FixedPoint m_xIdentityPerTurnFromOccupation;  // offset 0x98
    GameCore::FixedPoint m_xIdentityPerTurnFromStarvation;  // offset 0x9c
    GameCore::FixedPoint m_xIdentityPerTurnFromTradeRoutes;  // offset 0xa0
    GameCore::FixedPoint m_xIdentityPerTurnFromGovernor;  // offset 0xa4
    GameCore::FixedPoint m_xIdentityPerTurnFromHappiness;  // offset 0xa8
    GameCore::FixedPoint m_xIdentityPerTurnFromReligion;  // offset 0xac
    GameCore::FixedPoint m_xIdentityPerTurnFromInfluenceTokens;  // offset 0xb0
    GameCore::FixedPoint m_xIdentityPerTurnFromModifiers;  // offset 0xb4
    GameCore::FixedPoint m_xIdentityPerTurnFromOriginalOwnership;  // offset 0xb8
    GameCore::FixedPoint m_xIdentityPerTurnFromOwnershipBeforeOccupation;  // offset 0xbc
    GameCore::FixedPoint m_xIdentityPerTurnFromFreeCities;  // offset 0xc0
    GameCore::FixedPoint m_xIdentityPerTurnFromCityStates;  // offset 0xc4
    GameCore::PlayerTypes m_ePotentialTransferPlayer;  // offset 0xc8
    GameCore::PlayerTypes m_eMartialLawTargetPlayer;  // offset 0xcc
    GameCore::IdentityConversionOutcome m_eConversionOutcome;  // offset 0xd0
    int m_iTurnsToConversion;  // offset 0xd4
    bool m_bAlwaysFullyLoyal;  // offset 0xd8
    GameCore::LoyaltyLevels m_eLoyaltyLevel;  // offset 0xdc
};
}
#endif // XP2 scaffold
