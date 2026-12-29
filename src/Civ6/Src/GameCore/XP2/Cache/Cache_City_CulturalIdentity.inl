#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
namespace GameCore::Cache::City {
inline void CulturalIdentity::Check(const GameCore::City::CulturalIdentity * pkCulturalIdentity, const GameCore::Cache::City::CulturalIdentity::Values & kValues) {
    Values scratch;
    Fill(pkCulturalIdentity, scratch);
}
}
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
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::CulturalIdentity::GreatWorkIdentityPressureList & CulturalIdentity::GetGreatWorkIdentityPressures() const {
    return m_kValues.m_aGreatWorkIdentityPressures;
}
}
