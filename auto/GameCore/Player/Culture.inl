#pragma once
#include "GameCore/Player/Culture.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Culture.inl"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/City/Culture.hpp"
namespace GameCore::Player {
inline const GameCore::Player::Culture::CivicQueue & Culture::GetCivicQueue() const {
    return m_kCivicQueue.get();
}
}
namespace GameCore::Player {
inline int Culture::GetStaycationers() const {
    return m_iStaycationers.get();
}
}
namespace GameCore::Player {
inline bool Culture::IsDominantOver(GameCore::PlayerTypes ePlayer) const {
    return m_abDominantOver.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline void Culture::ChangeModifiedBoost(int iBoost) {
    m_iModifiedBoost.edit() += iBoost;
}
}
namespace GameCore::Player {
inline void Culture::SetCultureBombConvertsCity(bool bNewValue) {
    m_bCultureBombConvertsCity = bNewValue;
}
}
namespace GameCore::Player {
inline void Culture::ChangeFreeCivicBoostWonderEra(int iChange) {
    m_iFreeCivicBoostWonderEra.edit() += iChange;
}
}
namespace GameCore::Player {
inline void Culture::SetAutoThemedBuilding(GameCore::BuildingTypes eBuilding) {
    m_eAutoThemedBuilding = eBuilding;
}
}
namespace GameCore::Player {
inline void Culture::ChangeOtherGovernmentIntoleranceModifier(int iDelta) {
    m_iOtherGovernmentIntoleranceModifier = m_iOtherGovernmentIntoleranceModifier.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Culture::ChangeReligiousTourismReduction(int iDelta) {
    m_iReligiousTourismReduction = m_iReligiousTourismReduction.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Culture::ChangeExtraTradeRouteTourismModifier(int iDelta) {
    m_iExtraTradeRouteTourismModifier = m_iExtraTradeRouteTourismModifier.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Culture::ChangeAllGreatWorksTourismReplacement(int iAmount) {
    m_iAllGreatWorksTourismModifier = iAmount;
}
}
namespace GameCore::Player {
inline void Culture::ChangeAllGreatWorksYieldReplacement(int iAmount) {
    m_iAllGreatWorksYieldModifier = iAmount;
}
}
namespace GameCore::Player {
inline void Culture::ChangeAutoThemedWondersWithXSlots(int iAmount) {
    m_iAutoThemedWondersWithXSlots = iAmount;
}
}
namespace GameCore::Player {
inline void Culture::ChangeAutoThemedBuildingsWithXSlots(int iAmount) {
    m_iAutoThemedBuildingsWithXSlots = iAmount;
}
}
namespace GameCore::Player {
inline void Culture::ChangeOverallTourismReduction(int iDelta) {
    m_iOverallTourismReduction = m_iOverallTourismReduction.get() + iDelta;
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Culture::GetLifetimeCulture() const {
    return m_xLifetimeCulture.get();
}
}
namespace GameCore::Player {
inline bool Culture::IsInAnarchy() const {
    return m_iAnarchyEndTurn.get() >= 0;
}
}
namespace GameCore::Player {
inline int Culture::GetExtraTradeRouteTourismModifier() const {
    return m_iExtraTradeRouteTourismModifier.get();
}
}
namespace GameCore::Player {
inline bool Culture::CivicCompletedThisTurn() const {
    return m_bCivicCompletedThisTurn.get();
}
}
namespace GameCore::Player {
inline GameCore::CivicTypes Culture::GetCivicCompletedThisTurn() const {
    return m_eCivicCompletedThisTurn.get();
}
}
namespace GameCore::Player {
inline bool Culture::GovernmentChangeConsidered() const {
    return m_bGovernmentChangeConsidered;
}
}
namespace GameCore::Player {
inline GameCore::BuildingTypes Culture::GetAutoThemedBuilding() const {
    return m_eAutoThemedBuilding.get();
}
}
namespace GameCore::Player {
inline int Culture::GetAutoThemedWondersWithXSlots() const {
    return m_iAutoThemedWondersWithXSlots.get();
}
}
namespace GameCore::Player {
inline int Culture::GetAutoThemedBuildingsWithXSlots() const {
    return m_iAutoThemedBuildingsWithXSlots.get();
}
}
namespace GameCore::Player {
inline void Culture::SetTurnsUntilDominant(GameCore::PlayerTypes ePlayer, int iNewValue) {
    m_aiTurnsUntilDominant.edit()[static_cast<size_t>(ePlayer)] = iNewValue;
}
}
namespace GameCore::Player {
inline bool Culture::DoesCultureBombConvertsCity() const {
    return m_bCultureBombConvertsCity.get();
}
}
namespace GameCore::Player {
inline void Culture::SetAlwaysFullReligiousTourism(bool bNewValue) {
    m_bAlwaysFullReligiousTourism = static_cast<int>(bNewValue);
}
}
inline int GameCore::Player::Culture::GetAnarchyEndTurn() const { return m_iAnarchyEndTurn.get(); }
namespace GameCore::Player {
inline bool Culture::GetGovernmentUsageCount(GovernmentTypes eGovernment) const {
    return m_aiGovernmentUsageCount.get()[static_cast<int>(eGovernment)] != 0;
}
}
namespace GameCore::Player {
inline void Culture::ChangeOtherGovernmentIntoleranceMultiplier(int iDelta) {
    const FixedPoint delta(iDelta);
    m_iOtherGovernmentIntoleranceMultiplier += delta;
}
}
namespace GameCore::Player {
inline void Culture::ChangeTourismNationalParksModifier(int iModifier) {
    const FixedPoint delta(iModifier);
    m_xTourismNationalParksModifier += delta;
}
}
namespace GameCore::Player {
inline void Culture::ChangeCultureRateChange(FixedPoint xDelta) {
    SetCultureRateChange(GetCultureRateChange() + xDelta);
}
}
namespace GameCore::Player {
inline bool Culture::IsCultureBombTrigger(BuildingTypes eBuilding, bool * bCapturesOwnedTiles) const {
    bool bOutput = false;
    for (const auto& row : m_aCultureBombTriggers.get()) {
        if (row.m_eBuilding == eBuilding) {
            if (row.m_bCapturesOwnedTerritory && bCapturesOwnedTiles) {
                *bCapturesOwnedTiles = row.m_bCapturesOwnedTerritory;
                return true;
            } else if (bCapturesOwnedTiles) {
                bOutput = true;
            } else {
                return true;
            }
        }
    }
    if (bOutput) {
        *bCapturesOwnedTiles = false;
        return true;
    }
    return false;
}
}
namespace GameCore::Player {
inline bool Culture::IsCultureBombTrigger(ImprovementTypes eImprovement, bool * bCapturesOwnedTiles) const {
    bool bOutput = false;
    for (const auto& row : m_aCultureBombTriggers.get()) {
        if (row.m_eImprovement == eImprovement) {
            if (row.m_bCapturesOwnedTerritory && bCapturesOwnedTiles) {
                *bCapturesOwnedTiles = row.m_bCapturesOwnedTerritory;
                return true;
            } else if (bCapturesOwnedTiles) {
                bOutput = true;
            } else {
                return true;
            }
        }
    }
    if (bOutput) {
        *bCapturesOwnedTiles = false;
        return true;
    }
    return false;
}
}
