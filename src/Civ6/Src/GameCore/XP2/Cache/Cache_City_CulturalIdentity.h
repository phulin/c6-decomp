#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City::EventStream { class Entry; }
namespace GameCore::Cache::City { class Instance; }
namespace GameCore::City { class CulturalIdentity; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCulturalIdentity_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::City {

class CulturalIdentity {
public:
    struct Values;
private:
    using PlayerIdentityPresenceList = eastl::vector<GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence, eastl::allocator>;
    using CityIdentityPressureList = eastl::vector<GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure, eastl::allocator>;
    using GovernorIdentityPressureList = eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure, eastl::allocator>;
    using GreatWorkIdentityPressureList = eastl::vector<GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure, eastl::allocator>;
public:
    struct Values {
        GameCore::FixedPoint m_xLoyalty;
        GameCore::FixedPoint m_xMaxLoyalty;
        GameCore::FixedPoint m_xLoyaltyPerTurn;
        GameCore::FixedPoint m_xLoyaltyPerTurnFromIdentityPressureRatio;
        GameCore::Cache::City::CulturalIdentity::PlayerIdentityPresenceList m_aPlayerIdentitiesPresent;
        GameCore::Cache::City::CulturalIdentity::CityIdentityPressureList m_aCityIdentityPressures;
        GameCore::Cache::City::CulturalIdentity::GovernorIdentityPressureList m_aGovernorIdentityPressures;
        GameCore::Cache::City::CulturalIdentity::GreatWorkIdentityPressureList m_aGreatWorkIdentityPressures;
        GameCore::FixedPoint m_xIdentityPerTurnFromOwnership;
        GameCore::FixedPoint m_xIdentityPerTurnFromMartialLaw;
        GameCore::FixedPoint m_xIdentityPerTurnFromOccupation;
        GameCore::FixedPoint m_xIdentityPerTurnFromStarvation;
        GameCore::FixedPoint m_xIdentityPerTurnFromTradeRoutes;
        GameCore::FixedPoint m_xIdentityPerTurnFromGovernor;
        GameCore::FixedPoint m_xIdentityPerTurnFromHappiness;
        GameCore::FixedPoint m_xIdentityPerTurnFromReligion;
        GameCore::FixedPoint m_xIdentityPerTurnFromInfluenceTokens;
        GameCore::FixedPoint m_xIdentityPerTurnFromModifiers;
        GameCore::FixedPoint m_xIdentityPerTurnFromOriginalOwnership;
        GameCore::FixedPoint m_xIdentityPerTurnFromOwnershipBeforeOccupation;
        GameCore::FixedPoint m_xIdentityPerTurnFromFreeCities;
        GameCore::FixedPoint m_xIdentityPerTurnFromCityStates;
        GameCore::PlayerTypes m_ePotentialTransferPlayer;
        GameCore::PlayerTypes m_eMartialLawTargetPlayer;
        GameCore::IdentityConversionOutcome m_eConversionOutcome;
        int m_iTurnsToConversion;
        bool m_bAlwaysFullyLoyal;
        GameCore::LoyaltyLevels m_eLoyaltyLevel;
    };
protected:
    GameCore::Cache::City::Instance * m_pkParent;
    GameCore::Cache::City::CulturalIdentity::Values m_kValues;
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
};

} // namespace GameCore::Cache::City

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

namespace GameCore::Cache::City {
inline const GameCore::IdentityConversionOutcome CulturalIdentity::GetConversionOutcome() const {
    return m_kValues.m_eConversionOutcome;
}
}
namespace GameCore::Cache::City {
inline bool CulturalIdentity::IsAlwaysFullyLoyal() const {
    return m_kValues.m_bAlwaysFullyLoyal;
}
}
namespace GameCore::Cache::City {
inline GameCore::PlayerTypes CulturalIdentity::GetPotentialTransferPlayer() const {
    return m_kValues.m_ePotentialTransferPlayer;
}
}
namespace GameCore::Cache::City {
inline const int CulturalIdentity::GetTurnsToConversion() const {
    return m_kValues.m_iTurnsToConversion;
}
}
namespace GameCore::Cache::City {
inline GameCore::LoyaltyLevels CulturalIdentity::GetLoyaltyLevel() const {
    return m_kValues.m_eLoyaltyLevel;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetLoyalty() const {
    return m_kValues.m_xLoyalty;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetMaxLoyalty() const {
    return m_kValues.m_xMaxLoyalty;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetLoyaltyPerTurn() const {
    return m_kValues.m_xLoyaltyPerTurn;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio() const {
    return m_kValues.m_xLoyaltyPerTurnFromIdentityPressureRatio;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromOwnership() const {
    return m_kValues.m_xIdentityPerTurnFromOwnership;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromMartialLaw() const {
    return m_kValues.m_xIdentityPerTurnFromMartialLaw;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromOccupation() const {
    return m_kValues.m_xIdentityPerTurnFromOccupation;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromStarvation() const {
    return m_kValues.m_xIdentityPerTurnFromStarvation;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const {
    return m_kValues.m_xIdentityPerTurnFromTradeRoutes;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromGovernor() const {
    return m_kValues.m_xIdentityPerTurnFromGovernor;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromHappiness() const {
    return m_kValues.m_xIdentityPerTurnFromHappiness;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromReligion() const {
    return m_kValues.m_xIdentityPerTurnFromReligion;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromInfluenceTokens() const {
    return m_kValues.m_xIdentityPerTurnFromInfluenceTokens;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromModifiers() const {
    return m_kValues.m_xIdentityPerTurnFromModifiers;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership() const {
    return m_kValues.m_xIdentityPerTurnFromOriginalOwnership;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation() const {
    return m_kValues.m_xIdentityPerTurnFromOwnershipBeforeOccupation;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromFreeCities() const {
    return m_kValues.m_xIdentityPerTurnFromFreeCities;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromCityStates() const {
    return m_kValues.m_xIdentityPerTurnFromCityStates;
}
}
