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
#include "FAutoVariableAccess.inl"
#include "GameCore/ParentPtr.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FixedPointT.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "GameCore/Definitions/GetTerrainDefinitions.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/BoostSource.hpp"
#include "Localization/Functions.hpp"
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
    m_iImmediateTradingPostCount += iChange;
}
}
namespace GameCore::Player {
inline void Trade::ChangeAnyonePlunderFavor(int iDelta) {
    m_iAnyonePlunderFavor += iDelta;
}
}
namespace GameCore::Player {
inline void Trade::ChangeAnyoneTradeToFavor(int iDelta) {
    m_iAnyoneTradeToFavor += iDelta;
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
inline void Trade::ChangeInternationalYieldPerImprovementAtOrigin(YieldTypes eYield, ImprovementTypes eImprovement, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eImprovement);
    if (row < m_axFlatInternationalYieldPerImprovementAtOrigin.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatInternationalYieldPerImprovementAtOrigin.edit()[row][index] += xChange;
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
inline void Trade::ChangeExtraWaterRangeRefuel(int iChange) {
    if (!iChange) return;
    m_iExtraWaterRangeRefuel = static_cast<int>(static_cast<unsigned>(m_iExtraWaterRangeRefuel.get()) + iChange);
    Reporting::Event::Send(Reporting::Event::Type(0x39a17bf7u), static_cast<int>(GetPlayer().GetID()));
}
}
namespace GameCore::Player {
inline ReligionTypes Trade::GetYieldPerFollowerReligion() const {
    const auto& religion = GetPlayer().GetReligion();
    if (religion.GetReligionTypeCreated() != ReligionTypes::NO_RELIGION)
        return religion.GetReligionTypeCreated();
    if (religion.GetReligionInMajorityOfCities() != ReligionTypes::NO_RELIGION)
        return religion.GetReligionInMajorityOfCities();
    return ReligionTypes::NO_RELIGION;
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
namespace GameCore::Player {
inline int Trade::GetFreeTechBoostFirstTradingPostEachCiv() const {
    return m_iFreeTechBoostFirstTradingPostEachCiv.get();
}
}
namespace GameCore::Player {
inline int Trade::GetFreeCivicBoostFirstTradingPostEachCiv() const {
    return m_iFreeCivicBoostFirstTradingPostEachCiv.get();
}
}
namespace GameCore::Player {
inline void Trade::ChangeFlatYieldBonusForCulturalDominance(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusForCulturalDominance.get().size())
        m_axFlatYieldBonusForCulturalDominance.edit()[index] = m_axFlatYieldBonusForCulturalDominance.get()[index] + xChange;
}
}
namespace GameCore::Player {
inline void Trade::ChangeFlatYieldBonusToOthers(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusToOthers.get().size())
        m_axFlatYieldBonusToOthers.edit()[index] = m_axFlatYieldBonusToOthers.get()[index] + xChange;
}
}
namespace GameCore::Player {
inline FixedPoint Trade::GetYieldForPlayer(YieldTypes eYield, PlayerTypes eTradingPartner) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTradingPartner);
    if (row < m_axFlatYieldBonusPerPlayer.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatYieldBonusPerPlayer.get()[row][index];
    return FixedPoint(0);
}
}
namespace GameCore::Player {
inline void Trade::ChangeYieldForPlayer(YieldTypes eYield, PlayerTypes eTradingPartner, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTradingPartner);
    if (row < m_axFlatYieldBonusPerPlayer.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatYieldBonusPerPlayer.edit()[row][index] += xChange;
}
}
namespace GameCore::Player {
inline void Trade::ChangeExtraRouteRange(int iChange) {
    if (!iChange) return;
    m_iExtraRouteRange = static_cast<int>(static_cast<unsigned>(m_iExtraRouteRange.get()) + iChange);
    Reporting::Event::Send(0x39a17bf7u, static_cast<int>(GetPlayer().GetID()));
}
}
namespace GameCore::Player {
inline void Trade::ChangeExtraLandRangeRefuel(int iChange) {
    if (!iChange) return;
    m_iExtraLandRangeRefuel = static_cast<int>(static_cast<unsigned>(m_iExtraLandRangeRefuel.get()) + iChange);
    Reporting::Event::Send(0x39a17bf7u, static_cast<int>(GetPlayer().GetID()));
}
}
