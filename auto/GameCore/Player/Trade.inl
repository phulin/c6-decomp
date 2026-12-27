#pragma once
#include "GameCore/Player/Trade.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Trade.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Trade.hpp"
namespace GameCore::Player {
inline const GameCore::Player::Instance & Trade::GetPlayer() const {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline void Trade::AddForbidLandRouteDomestic() {
    m_iForbidLandRouteDomestic.edit() += 1;
}
}
namespace GameCore::Player {
inline void Trade::AddForbidLandRouteInternational() {
    m_iForbidLandRouteInternational.edit() += 1;
}
}
namespace GameCore::Player {
inline void Trade::RemoveForbidLandRouteDomestic() {
    m_iForbidLandRouteDomestic.edit() += -1;
}
}
namespace GameCore::Player {
inline void Trade::RemoveForbidLandRouteInternational() {
    m_iForbidLandRouteInternational.edit() += -1;
}
}
namespace GameCore::Player {
inline void Trade::ChangeFreeCivicBoostFirstTradingPostEachCiv(int iChange) {
    m_iFreeCivicBoostFirstTradingPostEachCiv.edit() += iChange;
}
}
namespace GameCore::Player {
inline void Trade::ChangeFreeTechBoostFirstTradingPostEachCiv(int iChange) {
    m_iFreeTechBoostFirstTradingPostEachCiv.edit() += iChange;
}
}
namespace GameCore::Player {
inline void Trade::SetGainTilesEnRouteRadius(int iNewValue) {
    m_iGainTilesEnRouteRadius = iNewValue;
}
}
namespace GameCore::Player {
inline void Trade::ChangeImmediateTradingPost(int iChange) {
    m_iImmediateTradingPostCount = m_iImmediateTradingPostCount.get() + iChange;
}
}
namespace GameCore::Player {
inline void Trade::ChangeAnyonePlunderFavor(int iDelta) {
    m_iAnyonePlunderFavor = m_iAnyonePlunderFavor.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Trade::ChangeAnyoneTradeToFavor(int iDelta) {
    m_iAnyoneTradeToFavor = m_iAnyoneTradeToFavor.get() + iDelta;
}
}
namespace GameCore::Player {
inline int Trade::IsImmediateTradingPost() const {
    return m_iImmediateTradingPostCount.get() > 0;
}
}
namespace GameCore::Player {
inline bool Trade::IsForbidLandRouteDomestic() const {
    return m_iForbidLandRouteDomestic.get() > 0;
}
}
namespace GameCore::Player {
inline bool Trade::IsForbidLandRouteInternational() const {
    return m_iForbidLandRouteInternational.get() > 0;
}
}
namespace GameCore::Player {
inline bool Trade::IsGainTilesEnRoute() const {
    return m_iGainTilesEnRouteRadius.get() > 0;
}
}
namespace GameCore::Player {
inline int Trade::GetGainTilesEnRouteRadius() const {
    return m_iGainTilesEnRouteRadius.get();
}
}
namespace GameCore::Player {
inline bool Trade::IsAnyonePlunder() const {
    return m_iAnyonePlunderFavor.get() > 0;
}
}
namespace GameCore::Player {
inline int Trade::GetAnyonePlunderFavor() const {
    return m_iAnyonePlunderFavor.get();
}
}
namespace GameCore::Player {
inline int Trade::GetAnyoneTradeToFavor() const {
    return m_iAnyoneTradeToFavor.get();
}
}
namespace GameCore::Player {
inline FixedPoint Trade::GetFlatYieldBonusForCulturalDominance(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusForCulturalDominance.get().size()) return m_axFlatYieldBonusForCulturalDominance.get()[index];
    return FixedPoint(0);
}
}
namespace GameCore::Player {
inline FixedPoint Trade::GetFlatYieldBonusForCityState(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusForCityState.get().size()) return m_axFlatYieldBonusForCityState.get()[index];
    return FixedPoint(0);
}
}
namespace GameCore::Player {
inline void Trade::ChangeFlatYieldBonusForCityState(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusForCityState.get().size())
        m_axFlatYieldBonusForCityState.edit()[index] = m_axFlatYieldBonusForCityState.get()[index] + xChange;
}
}
namespace GameCore::Player {
inline FixedPoint Trade::GetOriginYieldForSuzerainRoute(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axOriginYieldForSuzerainRoute.get().size()) return m_axOriginYieldForSuzerainRoute.get()[index];
    return FixedPoint(0);
}
}
namespace GameCore::Player {
inline void Trade::ChangeOriginYieldForSuzerainRoute(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axOriginYieldForSuzerainRoute.get().size())
        m_axOriginYieldForSuzerainRoute.edit()[index] = m_axOriginYieldForSuzerainRoute.get()[index] + xChange;
}
}
namespace GameCore::Player {
inline FixedPoint Trade::GetDestinationYieldForSuzerainRoute(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axDestinationYieldForSuzerainRoute.get().size()) return m_axDestinationYieldForSuzerainRoute.get()[index];
    return FixedPoint(0);
}
}
namespace GameCore::Player {
inline void Trade::ChangeDestinationYieldForSuzerainRoute(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axDestinationYieldForSuzerainRoute.get().size())
        m_axDestinationYieldForSuzerainRoute.edit()[index] = m_axDestinationYieldForSuzerainRoute.get()[index] + xChange;
}
}
namespace GameCore::Player {
inline FixedPoint Trade::GetInternationalYieldPerImprovementAtOrigin(YieldTypes eYield, ImprovementTypes eImprovement) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eImprovement);
    if (row < m_axFlatInternationalYieldPerImprovementAtOrigin.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatInternationalYieldPerImprovementAtOrigin.get()[row][index];
    return FixedPoint(0);
}
}
namespace GameCore::Player {
inline FixedPoint Trade::GetYieldPerFollower(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusPerFollower.get().size()) return m_axYieldBonusPerFollower.get()[index];
    return FixedPoint(0);
}
}
namespace GameCore::Player {
inline void Trade::ChangeYieldPerFollower(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusPerFollower.get().size())
        m_axYieldBonusPerFollower.edit()[index] += xChange;
}
}
namespace GameCore::Player {
inline int Trade::GetTradeRouteCapacityIncreaseOnMeeting() const {
    return m_iTradeRouteCapacityIncreaseOnMeeting.get();
}
}
namespace GameCore::Player {
inline void Trade::ChangeTradeRouteCapacityIncreaseOnMeeting(int iChange) {
    m_iTradeRouteCapacityIncreaseOnMeeting.edit() += iChange;
}
}
