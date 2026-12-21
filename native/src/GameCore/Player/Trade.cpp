#include "FAutoVariableAccess.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/Trade.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b97f60
const GameCore::Player::Instance & Trade::GetPlayer() const {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "FixedPointT.inl"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Trade.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Trade.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/BoostSource.hpp"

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

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b96210
FixedPoint Trade::GetFlatYieldBonus(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonus.get().size()) return m_axFlatYieldBonus.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b96260
void Trade::ChangeFlatYieldBonus(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonus.get().size())
        m_axFlatYieldBonus.edit()[index] = m_axFlatYieldBonus.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b962d0
FixedPoint Trade::GetFlatYieldBonusForDomestic(YieldTypes eYield, bool bIntercontinental) const {
    const auto index = static_cast<unsigned>(eYield);
    if (bIntercontinental) {
        if (index < m_axFlatYieldBonusForIntercontinentalDomestic.get().size())
            return m_axFlatYieldBonusForIntercontinentalDomestic.get()[index];
    } else if (index < m_axFlatYieldBonusForDomestic.get().size()) {
        return m_axFlatYieldBonusForDomestic.get()[index];
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b96330
void Trade::ChangeFlatYieldBonusForDomestic(YieldTypes eYield, bool bIntercontinental, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (bIntercontinental) {
        if (index < m_axFlatYieldBonusForIntercontinentalDomestic.get().size())
            m_axFlatYieldBonusForIntercontinentalDomestic.edit()[index] = m_axFlatYieldBonusForIntercontinentalDomestic.get()[index] + xChange;
    } else if (index < m_axFlatYieldBonusForDomestic.get().size()) {
        m_axFlatYieldBonusForDomestic.edit()[index] = m_axFlatYieldBonusForDomestic.get()[index] + xChange;
    }
}

// Linux XP2 RVA 0x2b963e0
FixedPoint Trade::GetPerSpecialtyDistrictYieldBonusForDomestic(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axPerSpecialtyDistrictYieldBonusForDomestic.get().size()) return m_axPerSpecialtyDistrictYieldBonusForDomestic.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b96430
void Trade::ChangePerSpecialtyDistrictYieldBonusForDomestic(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axPerSpecialtyDistrictYieldBonusForDomestic.get().size())
        m_axPerSpecialtyDistrictYieldBonusForDomestic.edit()[index] = m_axPerSpecialtyDistrictYieldBonusForDomestic.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b964a0
FixedPoint Trade::GetPerSpecialtyDistrictYieldBonusForInternational(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axPerSpecialtyDistrictYieldBonusForInternational.get().size()) return m_axPerSpecialtyDistrictYieldBonusForInternational.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b964f0
void Trade::ChangePerSpecialtyDistrictYieldBonusForInternational(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axPerSpecialtyDistrictYieldBonusForInternational.get().size())
        m_axPerSpecialtyDistrictYieldBonusForInternational.edit()[index] = m_axPerSpecialtyDistrictYieldBonusForInternational.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b96560
FixedPoint Trade::GetFlatYieldBonusForCulturalDominance(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusForCulturalDominance.get().size()) return m_axFlatYieldBonusForCulturalDominance.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b965b0
void Trade::ChangeFlatYieldBonusForCulturalDominance(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusForCulturalDominance.get().size())
        m_axFlatYieldBonusForCulturalDominance.edit()[index] = m_axFlatYieldBonusForCulturalDominance.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b96620
FixedPoint Trade::GetFlatYieldBonusForInternational(YieldTypes eYield, bool bIntercontinental) const {
    const auto index = static_cast<unsigned>(eYield);
    if (bIntercontinental) {
        if (index < m_axFlatYieldBonusForIntercontinentalInternational.get().size())
            return m_axFlatYieldBonusForIntercontinentalInternational.get()[index];
    } else if (index < m_axFlatYieldBonusForInternational.get().size()) {
        return m_axFlatYieldBonusForInternational.get()[index];
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b96680
void Trade::ChangeFlatYieldBonusForInternational(YieldTypes eYield, bool bIntercontinental, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (bIntercontinental) {
        if (index < m_axFlatYieldBonusForIntercontinentalInternational.get().size())
            m_axFlatYieldBonusForIntercontinentalInternational.edit()[index] = m_axFlatYieldBonusForIntercontinentalInternational.get()[index] + xChange;
    } else if (index < m_axFlatYieldBonusForInternational.get().size()) {
        m_axFlatYieldBonusForInternational.edit()[index] = m_axFlatYieldBonusForInternational.get()[index] + xChange;
    }
}

// Linux XP2 RVA 0x2b97ea0
FixedPoint Trade::GetFlatYieldBonusForCityState(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusForCityState.get().size()) return m_axFlatYieldBonusForCityState.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b97ef0
void Trade::ChangeFlatYieldBonusForCityState(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusForCityState.get().size())
        m_axFlatYieldBonusForCityState.edit()[index] = m_axFlatYieldBonusForCityState.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b96730
FixedPoint Trade::GetCityStateDistrictTradeRouteBonus(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusForDistrictsCityState.get().size()) return m_axYieldBonusForDistrictsCityState.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b96780
void Trade::ChangeCityStateDistrictTradeRouteBonus(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusForDistrictsCityState.get().size())
        m_axYieldBonusForDistrictsCityState.edit()[index] = m_axYieldBonusForDistrictsCityState.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b967f0
FixedPoint Trade::GetOriginYieldForAllyRoute(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axOriginYieldForAllyRoute.get().size()) return m_axOriginYieldForAllyRoute.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b96840
void Trade::ChangeOriginYieldForAllyRoute(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axOriginYieldForAllyRoute.get().size())
        m_axOriginYieldForAllyRoute.edit()[index] = m_axOriginYieldForAllyRoute.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b968b0
FixedPoint Trade::GetDestinationYieldForAllyRoute(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axDestinationYieldForAllyRoute.get().size()) return m_axDestinationYieldForAllyRoute.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b96900
void Trade::ChangeDestinationYieldForAllyRoute(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axDestinationYieldForAllyRoute.get().size())
        m_axDestinationYieldForAllyRoute.edit()[index] = m_axDestinationYieldForAllyRoute.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b96970
FixedPoint Trade::GetOriginYieldForSuzerainRoute(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axOriginYieldForSuzerainRoute.get().size()) return m_axOriginYieldForSuzerainRoute.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b969c0
void Trade::ChangeOriginYieldForSuzerainRoute(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axOriginYieldForSuzerainRoute.get().size())
        m_axOriginYieldForSuzerainRoute.edit()[index] = m_axOriginYieldForSuzerainRoute.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b96a30
FixedPoint Trade::GetDestinationYieldForSuzerainRoute(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axDestinationYieldForSuzerainRoute.get().size()) return m_axDestinationYieldForSuzerainRoute.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b96a80
void Trade::ChangeDestinationYieldForSuzerainRoute(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axDestinationYieldForSuzerainRoute.get().size())
        m_axDestinationYieldForSuzerainRoute.edit()[index] = m_axDestinationYieldForSuzerainRoute.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b96af0
FixedPoint Trade::GetFlatYieldBonusToOthers(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusToOthers.get().size()) return m_axFlatYieldBonusToOthers.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b96b40
void Trade::ChangeFlatYieldBonusToOthers(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusToOthers.get().size())
        m_axFlatYieldBonusToOthers.edit()[index] = m_axFlatYieldBonusToOthers.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b974a0
FixedPoint Trade::GetInternationalYieldPerImprovementAtOrigin(YieldTypes eYield, ImprovementTypes eImprovement) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eImprovement);
    if (row < m_axFlatInternationalYieldPerImprovementAtOrigin.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatInternationalYieldPerImprovementAtOrigin.get()[row][index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b97520
void Trade::ChangeInternationalYieldPerImprovementAtOrigin(YieldTypes eYield, ImprovementTypes eImprovement, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eImprovement);
    if (row < m_axFlatInternationalYieldPerImprovementAtOrigin.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatInternationalYieldPerImprovementAtOrigin.edit()[row][index] += xChange;
}

// Linux XP2 RVA 0x2b96cd0
FixedPoint Trade::GetYieldPerTradingPostInForeignCity(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    FixedPoint result(0);
    if (index < m_axYieldBonusPerTradingPostInForeignCity.get().size()) {
        result += m_axYieldBonusPerTradingPostInForeignCity.get()[index];
        if (eYield == YIELD_GOLD)
            result += FixedPoint(Context::Globals::GetParameters()->TRADING_POST_GOLD_IN_FOREIGN_CITY());
    }
    return result;
}

// Linux XP2 RVA 0x2b96d50
void Trade::ChangeYieldPerTradingPostInForeignCity(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusPerTradingPostInForeignCity.get().size())
        m_axYieldBonusPerTradingPostInForeignCity.edit()[index] += xChange;
}

// Linux XP2 RVA 0x2b96da0
FixedPoint Trade::GetYieldPerTradingPostInOwnCity(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    FixedPoint result(0);
    if (index < m_axYieldBonusPerTradingPostInOwnCity.get().size()) {
        result += m_axYieldBonusPerTradingPostInOwnCity.get()[index];
        if (eYield == YIELD_GOLD)
            result += FixedPoint(Context::Globals::GetParameters()->TRADING_POST_GOLD_IN_OWN_CITY());
    }
    return result;
}

// Linux XP2 RVA 0x2b96e20
void Trade::ChangeYieldPerTradingPostInOwnCity(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusPerTradingPostInOwnCity.get().size())
        m_axYieldBonusPerTradingPostInOwnCity.edit()[index] += xChange;
}

// Linux XP2 RVA 0x2b97590
FixedPoint Trade::GetYieldPerPathTile(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusPerPathTile.get().size()) return m_axYieldBonusPerPathTile.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b975e0
void Trade::ChangeYieldPerPathTile(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusPerPathTile.get().size())
        m_axYieldBonusPerPathTile.edit()[index] += xChange;
}

// Linux XP2 RVA 0x2b97630
FixedPoint Trade::GetYieldPerFollower(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusPerFollower.get().size()) return m_axYieldBonusPerFollower.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b976d0
void Trade::ChangeYieldPerFollower(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusPerFollower.get().size())
        m_axYieldBonusPerFollower.edit()[index] += xChange;
}

// Linux XP2 RVA 0x2b96e70
FixedPoint Trade::GetInternationalYieldModifier(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axInternationalYieldModifier.get().size()) return m_axInternationalYieldModifier.get()[index];
    return FixedPoint(1);
}

// Linux XP2 RVA 0x2b96ec0
void Trade::ChangeInternationalYieldModifier(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axInternationalYieldModifier.get().size())
        m_axInternationalYieldModifier.edit()[index] = m_axInternationalYieldModifier.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b96f30
FixedPoint Trade::GetOriginYieldModifier(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axOriginYieldModifier.get().size()) return m_axOriginYieldModifier.get()[index];
    return FixedPoint(1);
}

// Linux XP2 RVA 0x2b96f80
void Trade::ChangeOriginYieldModifier(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axOriginYieldModifier.get().size())
        m_axOriginYieldModifier.edit()[index] = m_axOriginYieldModifier.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b96ff0
FixedPoint Trade::GetDestinationYieldModifier(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axDestinationYieldModifier.get().size()) return m_axDestinationYieldModifier.get()[index];
    return FixedPoint(1);
}

// Linux XP2 RVA 0x2b97040
void Trade::ChangeDestinationYieldModifier(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axDestinationYieldModifier.get().size())
        m_axDestinationYieldModifier.edit()[index] = m_axDestinationYieldModifier.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b971d0
FixedPoint Trade::GetYieldForPlayer(YieldTypes eYield, PlayerTypes eTradingPartner) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTradingPartner);
    if (row < m_axFlatYieldBonusPerPlayer.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatYieldBonusPerPlayer.get()[row][index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b97250
void Trade::ChangeYieldForPlayer(YieldTypes eYield, PlayerTypes eTradingPartner, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTradingPartner);
    if (row < m_axFlatYieldBonusPerPlayer.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatYieldBonusPerPlayer.edit()[row][index] += xChange;
}

// Linux XP2 RVA 0x2b972c0
FixedPoint Trade::GetOriginYieldPerImprovementAtDestination(YieldTypes eYield, ImprovementTypes eImprovement) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eImprovement);
    if (row < m_axFlatOriginYieldPerImprovementAtDestination.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatOriginYieldPerImprovementAtDestination.get()[row][index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b97340
void Trade::ChangeOriginYieldPerImprovementAtDestination(YieldTypes eYield, ImprovementTypes eImprovement, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eImprovement);
    if (row < m_axFlatOriginYieldPerImprovementAtDestination.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatOriginYieldPerImprovementAtDestination.edit()[row][index] += xChange;
}

// Linux XP2 RVA 0x2b973b0
FixedPoint Trade::GetDestinationYieldPerImprovementAtDestination(YieldTypes eYield, ImprovementTypes eImprovement) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eImprovement);
    if (row < m_axFlatDestinationYieldPerImprovementAtDestination.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatDestinationYieldPerImprovementAtDestination.get()[row][index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b97430
void Trade::ChangeDestinationYieldPerImprovementAtDestination(YieldTypes eYield, ImprovementTypes eImprovement, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eImprovement);
    if (row < m_axFlatDestinationYieldPerImprovementAtDestination.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatDestinationYieldPerImprovementAtDestination.edit()[row][index] += xChange;
}

// Linux XP2 RVA 0x2b97720
FixedPoint Trade::GetOriginYieldPerTerrainForDomestic(YieldTypes eYield, TerrainTypes eTerrain) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTerrain);
    if (row < m_axFlatOriginYieldPerTerrainForDomestic.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatOriginYieldPerTerrainForDomestic.get()[row][index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b977a0
void Trade::ChangeOriginYieldPerTerrainForDomestic(YieldTypes eYield, TerrainTypes eTerrain, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTerrain);
    if (row < m_axFlatOriginYieldPerTerrainForDomestic.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatOriginYieldPerTerrainForDomestic.edit()[row][index] += xChange;
}

// Linux XP2 RVA 0x2b97810
FixedPoint Trade::GetDestinationYieldPerTerrainForDomestic(YieldTypes eYield, TerrainTypes eTerrain) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTerrain);
    if (row < m_axFlatDestinationYieldPerTerrainForDomestic.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatDestinationYieldPerTerrainForDomestic.get()[row][index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b97890
void Trade::ChangeDestinationYieldPerTerrainForDomestic(YieldTypes eYield, TerrainTypes eTerrain, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTerrain);
    if (row < m_axFlatDestinationYieldPerTerrainForDomestic.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatDestinationYieldPerTerrainForDomestic.edit()[row][index] += xChange;
}

// Linux XP2 RVA 0x2b97900
FixedPoint Trade::GetOriginYieldPerTerrainForInternational(YieldTypes eYield, TerrainTypes eTerrain) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTerrain);
    if (row < m_axFlatOriginYieldPerTerrainForInternational.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatOriginYieldPerTerrainForInternational.get()[row][index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b97980
void Trade::ChangeOriginYieldPerTerrainForInternational(YieldTypes eYield, TerrainTypes eTerrain, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTerrain);
    if (row < m_axFlatOriginYieldPerTerrainForInternational.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatOriginYieldPerTerrainForInternational.edit()[row][index] += xChange;
}

// Linux XP2 RVA 0x2b979f0
FixedPoint Trade::GetDestinationYieldPerTerrainForInternational(YieldTypes eYield, TerrainTypes eTerrain) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTerrain);
    if (row < m_axFlatDestinationYieldPerTerrainForInternational.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatDestinationYieldPerTerrainForInternational.get()[row][index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b97a70
void Trade::ChangeDestinationYieldPerTerrainForInternational(YieldTypes eYield, TerrainTypes eTerrain, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTerrain);
    if (row < m_axFlatDestinationYieldPerTerrainForInternational.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatDestinationYieldPerTerrainForInternational.edit()[row][index] += xChange;
}

// Linux XP2 RVA 0x2b95e20
void Trade::ChangeOutgoingRouteCapacity(int iChange) {
    if (!iChange) return;
    m_iOutgoingRouteCapacity = static_cast<int>(static_cast<unsigned>(m_iOutgoingRouteCapacity.get()) + iChange);
    Reporting::Event::Send(Reporting::Event::Type(0xa5423bfeu), static_cast<int>(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b95ea0
void Trade::ChangeExtraRouteRange(int iChange) {
    if (!iChange) return;
    m_iExtraRouteRange = static_cast<int>(static_cast<unsigned>(m_iExtraRouteRange.get()) + iChange);
    Reporting::Event::Send(Reporting::Event::Type(0x39a17bf7u), static_cast<int>(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b95f60
void Trade::ChangeExtraLandRangeRefuel(int iChange) {
    if (!iChange) return;
    m_iExtraLandRangeRefuel = static_cast<int>(static_cast<unsigned>(m_iExtraLandRangeRefuel.get()) + iChange);
    Reporting::Event::Send(Reporting::Event::Type(0x39a17bf7u), static_cast<int>(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b95fe0
void Trade::ChangeExtraWaterRangeRefuel(int iChange) {
    if (!iChange) return;
    m_iExtraWaterRangeRefuel = static_cast<int>(static_cast<unsigned>(m_iExtraWaterRangeRefuel.get()) + iChange);
    Reporting::Event::Send(Reporting::Event::Type(0x39a17bf7u), static_cast<int>(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b96050
void Trade::ChangeInternationalMajorsTradeDisabledCount(int iDelta) {
    const bool wasDisabled = IsInternationalMajorsTradeDisabled();
    m_iInternationalMajorsTradeDisabledCount = m_iInternationalMajorsTradeDisabledCount.get() + iDelta;
    if (IsInternationalMajorsTradeDisabled() && !wasDisabled)
        GameCore::Trade::Manager::Edit().DisableInternationalMajorsRoutesForPlayer(GetPlayer().GetID());
}

// Linux XP2 RVA 0x2b960d0
void Trade::ChangeInternationalMinorsTradeDisabledCount(int iDelta) {
    const bool wasDisabled = IsInternationalMinorsTradeDisabled();
    m_iInternationalMinorsTradeDisabledCount = m_iInternationalMinorsTradeDisabledCount.get() + iDelta;
    if (IsInternationalMinorsTradeDisabled() && !wasDisabled)
        GameCore::Trade::Manager::Edit().DisableInternationalMinorsRoutesForPlayer(GetPlayer().GetID());
}

// Linux XP2 RVA 0x2b96150
void Trade::ChangeDomesticTradeDisabledCount(int iDelta) {
    const bool wasDisabled = IsDomesticTradeDisabled();
    m_iDomesticTradeDisabledCount = m_iDomesticTradeDisabledCount.get() + iDelta;
    if (IsDomesticTradeDisabled() && !wasDisabled)
        GameCore::Trade::Manager::Edit().DisableDomesticRoutesForPlayer(GetPlayer().GetID());
}

// Linux XP2 RVA 0x2b95dd0
int Trade::CountOutgoingRoutes() const {
    if (!Context::Globals::GetGame()) return 0;
    return GameCore::Trade::Manager::Get().CountOutgoingRoutes(GetPlayer().GetID());
}

// Linux XP2 RVA 0x2b961c0
int Trade::CalcFavorPerTurnFromTradePartners() const {
    const int count = GameCore::Trade::Manager::Get().CountOutgoingMajorTradingPartners(GetPlayer().GetID());
    return count * Context::Globals::GetParameters()->WORLD_CONGRESS_TRADE_PARTNER_FAVOR_PER_TURN();
}

// Linux XP2 RVA 0x2b97680
ReligionTypes Trade::GetYieldPerFollowerReligion() const {
    const auto& religion = GetPlayer().GetReligion();
    if (religion.GetReligionTypeCreated() != ReligionTypes::NO_RELIGION)
        return religion.GetReligionTypeCreated();
    if (religion.GetReligionInMajorityOfCities() != ReligionTypes::NO_RELIGION)
        return religion.GetReligionInMajorityOfCities();
    return ReligionTypes::NO_RELIGION;
}

// Linux XP2 RVA 0x2b97e00
void Trade::OnPlayersMet(Instance * firstPlayer, Instance * secondPlayer) {
    if (!firstPlayer || !secondPlayer || !firstPlayer->IsMajor() || !secondPlayer->IsMajor()) return;
    if (firstPlayer->GetID() != GetPlayer().GetID() && secondPlayer->GetID() != GetPlayer().GetID()) return;
    if (GetTradeRouteCapacityIncreaseOnMeeting() > 0)
        ChangeOutgoingRouteCapacity(GetTradeRouteCapacityIncreaseOnMeeting());
}

} // namespace GameCore::Player

namespace GameCore { extern YieldTypes YIELD_CULTURE, YIELD_SCIENCE; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b93e00
void Trade::Initialize(Instance * pPlayer) {
    m_pPlayer = ParentPtr<Instance>(pPlayer);
    Reset();
    if (pPlayer->IsParticipant())
        m_syncArchive.SetID(ComponentID(GetPlayer().GetID(), 0, ComponentID::PLAYER_TRADE).GetBits());
    else
        m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2b95c50
void Trade::DoTurnActivate() {
    for (const auto& unit : GetPlayer().GetUnits()) {
        if (!unit.IsDelayedDeath() && unit.GetDefinition() && unit.GetDefinition()->IsMakeTradeRoute() &&
            !unit.GetTrade().IsOnActiveRoute())
            GameCore::Trade::Manager::Edit().UpdatePathsForIdleTrader(unit);
    }
}

// Linux XP2 RVA 0x2b95d30
void Trade::CheckCapacityNotification() {
    const int capacity = GetOutgoingRouteCapacity();
    const int previous = m_iNotifiedOutgoingRouteCapacity.get();
    if (capacity == previous) return;
    if (capacity > 0 && capacity > previous && capacity > CountOutgoingRoutes())
        Reporting::Notification::Send(GetPlayer().GetID(), Reporting::Notification::Type(0xcce487d2u));
    m_iNotifiedOutgoingRouteCapacity = GetOutgoingRouteCapacity();
}

// Linux XP2 RVA 0x2b96bb0
FixedPoint Trade::GetYieldBonusForProgressDifference(YieldTypes eYield, PlayerTypes eTradingPartner) const {
    int result = 0;
    if (Context::Globals::GetPlayer(eTradingPartner).IsMajor()) {
        int difference;
        if (eYield == YIELD_CULTURE) {
            difference = Context::Globals::GetPlayer(eTradingPartner).GetCulture().GetNumCivicsCompleted(false);
            difference -= m_pPlayer->GetCulture().GetNumCivicsCompleted(false);
            if (difference > 0) {
                const int divisor = m_iTechsCivicsPerYield.get();
                if (divisor) result = (difference + divisor - 1) / divisor;
            }
        } else if (eYield == YIELD_SCIENCE) {
            difference = Context::Globals::GetPlayer(eTradingPartner).GetTechs().GetNumTechsResearched(false);
            difference -= m_pPlayer->GetTechs().GetNumTechsResearched(false);
            if (difference > 0) {
                const int divisor = m_iTechsCivicsPerYield.get();
                if (divisor) result = (difference + divisor - 1) / divisor;
            }
        }
    }
    return FixedPoint(result);
}

// Linux XP2 RVA 0x2b970b0
bool Trade::HasTradingPostInOpponentCity(PlayerTypes eOpponent, bool bMustBeActive) const {
    const auto& cities = Context::Globals::GetPlayer(eOpponent).GetCities();
    for (auto city = cities.begin(); city != cities.end(); city++) {
        if (city->GetTrade().HasActiveTradingPost(m_pPlayer->GetID())) return true;
        if (!bMustBeActive && city->GetTrade().HasInactiveTradingPost(m_pPlayer->GetID())) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b97cc0
void Trade::OnTradePostToBeCreated(City::Instance * city, Instance & player) {
    if (player.GetID() != GetPlayer().GetID() || !city) return;
    const auto owner = city->GetOwner();
    const auto index = static_cast<unsigned>(owner);
    if (index >= 64 || owner == player.GetID() || city->IsCityState()) return;
    if (GetFreeTechBoostFirstTradingPostEachCiv() > 0 && !m_vbCivReceivedTechBoostFirstTradingPost.get()[index]) {
        player.EditTechs().GrantRandomBoostGoodyHut(GetFreeTechBoostFirstTradingPostEachCiv(), BOOST_SOURCE_TRADING_POST);
        m_vbCivReceivedTechBoostFirstTradingPost.edit()[index] = true;
    }
    if (GetFreeCivicBoostFirstTradingPostEachCiv() > 0 && !m_vbCivReceivedCivicBoostFirstTradingPost.get()[index]) {
        player.EditCulture().GrantRandomBoostGoodyHut(GetFreeCivicBoostFirstTradingPostEachCiv(), BOOST_SOURCE_TRADING_POST);
        m_vbCivReceivedCivicBoostFirstTradingPost.edit()[index] = true;
    }
}

} // namespace GameCore::Player
