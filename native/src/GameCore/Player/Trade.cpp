#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Context/Globals.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2421130
void Trade::AddForbidLandRouteDomestic() {
    m_iForbidLandRouteDomestic.edit() += 1;
}

// Linux XP2 RVA 0x2421150
void Trade::AddForbidLandRouteInternational() {
    m_iForbidLandRouteInternational.edit() += 1;
}

// Linux XP2 RVA 0x2421170
void Trade::RemoveForbidLandRouteDomestic() {
    m_iForbidLandRouteDomestic.edit() += -1;
}

// Linux XP2 RVA 0x2421190
void Trade::RemoveForbidLandRouteInternational() {
    m_iForbidLandRouteInternational.edit() += -1;
}

// Linux XP2 RVA 0x24211c0
void Trade::ChangeFreeCivicBoostFirstTradingPostEachCiv(int iChange) {
    m_iFreeCivicBoostFirstTradingPostEachCiv.edit() += iChange;
}

// Linux XP2 RVA 0x2421220
void Trade::ChangeFreeTechBoostFirstTradingPostEachCiv(int iChange) {
    m_iFreeTechBoostFirstTradingPostEachCiv.edit() += iChange;
}

// Linux XP2 RVA 0x2422440
void Trade::ChangeTradeRouteCapacityIncreaseOnMeeting(int iChange) {
    m_iTradeRouteCapacityIncreaseOnMeeting.edit() += iChange;
}

// Linux XP2 RVA 0x2428c30
void Trade::SetGainTilesEnRouteRadius(int iNewValue) {
    m_iGainTilesEnRouteRadius = iNewValue;
}

// Linux XP2 RVA 0x2428c80
void Trade::ChangeImmediateTradingPost(int iChange) {
    m_iImmediateTradingPostCount = m_iImmediateTradingPostCount.get() + iChange;
}

// Linux XP2 RVA 0x242aff0
void Trade::ChangeAnyonePlunderFavor(int iDelta) {
    m_iAnyonePlunderFavor = m_iAnyonePlunderFavor.get() + iDelta;
}

// Linux XP2 RVA 0x242b020
void Trade::ChangeAnyoneTradeToFavor(int iDelta) {
    m_iAnyoneTradeToFavor = m_iAnyoneTradeToFavor.get() + iDelta;
}

// Linux XP2 RVA 0x2b95c40
void Trade::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2b95dc0
int Trade::GetOutgoingRouteCapacity() const {
    return m_iOutgoingRouteCapacity.get();
}

// Linux XP2 RVA 0x2b95f00
int Trade::GetImprovedRouteLevel() const {
    return m_iImprovedRouteLevel.get();
}

// Linux XP2 RVA 0x2b96040
bool Trade::IsInternationalMajorsTradeDisabled() const {
    return m_iInternationalMajorsTradeDisabledCount.get() > 0;
}

// Linux XP2 RVA 0x2b960c0
bool Trade::IsInternationalMinorsTradeDisabled() const {
    return m_iInternationalMinorsTradeDisabledCount.get() > 0;
}

// Linux XP2 RVA 0x2b96140
bool Trade::IsDomesticTradeDisabled() const {
    return m_iDomesticTradeDisabledCount.get() > 0;
}

// Linux XP2 RVA 0x2b96cb0
void Trade::ChangeYieldBonusForProgressDifference(int iTechsCivicsPerYield) {
    m_iTechsCivicsPerYield = iTechsCivicsPerYield;
}

// Linux XP2 RVA 0x2b97f60
const GameCore::Player::Instance & Trade::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b98640
int Trade::GetFreeTechBoostFirstTradingPostEachCiv() const {
    return m_iFreeTechBoostFirstTradingPostEachCiv.get();
}

// Linux XP2 RVA 0x2b98650
int Trade::GetFreeCivicBoostFirstTradingPostEachCiv() const {
    return m_iFreeCivicBoostFirstTradingPostEachCiv.get();
}

// Linux XP2 RVA 0x2b98660
int Trade::GetTradeRouteCapacityIncreaseOnMeeting() const {
    return m_iTradeRouteCapacityIncreaseOnMeeting.get();
}

// Linux XP2 RVA 0x2c0d3a0
int Trade::IsImmediateTradingPost() const {
    return m_iImmediateTradingPostCount.get() > 0;
}

// Linux XP2 RVA 0x2c0d680
bool Trade::IsForbidLandRouteDomestic() const {
    return m_iForbidLandRouteDomestic.get() > 0;
}

// Linux XP2 RVA 0x2c0d690
bool Trade::IsForbidLandRouteInternational() const {
    return m_iForbidLandRouteInternational.get() > 0;
}

// Linux XP2 RVA 0x2c10d00
bool Trade::IsGainTilesEnRoute() const {
    return m_iGainTilesEnRouteRadius.get() > 0;
}

// Linux XP2 RVA 0x2c10d10
int Trade::GetGainTilesEnRouteRadius() const {
    return m_iGainTilesEnRouteRadius.get();
}

// Linux XP2 RVA 0x2d940e0
bool Trade::IsAnyonePlunder() const {
    return m_iAnyonePlunderFavor.get() > 0;
}

// Linux XP2 RVA 0x2d940f0
int Trade::GetAnyonePlunderFavor() const {
    return m_iAnyonePlunderFavor.get();
}

// Linux XP2 RVA 0x2dc6c80
int Trade::GetAnyoneTradeToFavor() const {
    return m_iAnyoneTradeToFavor.get();
}

// Linux XP2 RVA 0x2b95e80
int Trade::GetRouteRange() const {
    return Context::Globals::GetParameters()->TRADE_ROUTE_BASE_RANGE() + m_iExtraRouteRange.get();
}

// Linux XP2 RVA 0x2b95f10
void Trade::ChangeImprovedRouteLevel(int iChange) {
    if (iChange) m_iImprovedRouteLevel = m_iImprovedRouteLevel.get() + iChange;
}

// Linux XP2 RVA 0x2b95f40
int Trade::GetLandRangeRefuel() const {
    return Context::Globals::GetParameters()->TRADE_ROUTE_LAND_RANGE_REFUEL() + m_iExtraLandRangeRefuel.get();
}

// Linux XP2 RVA 0x2b95fc0
int Trade::GetWaterRangeRefuel() const {
    return Context::Globals::GetParameters()->TRADE_ROUTE_WATER_RANGE_REFUEL() + m_iExtraWaterRangeRefuel.get();
}

} // namespace GameCore::Player
