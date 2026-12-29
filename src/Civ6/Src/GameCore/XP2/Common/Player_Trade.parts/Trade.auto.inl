#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetTerrainDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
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
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Trade::ChangeFlatYieldBonusForCityState(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusForCityState.get().size())
        m_axFlatYieldBonusForCityState.edit()[index] = m_axFlatYieldBonusForCityState.get()[index] + xChange;
}
}
namespace GameCore::Player {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Trade::ChangeOriginYieldForSuzerainRoute(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axOriginYieldForSuzerainRoute.get().size())
        m_axOriginYieldForSuzerainRoute.edit()[index] = m_axOriginYieldForSuzerainRoute.get()[index] + xChange;
}
}
namespace GameCore::Player {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Trade::ChangeDestinationYieldForSuzerainRoute(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axDestinationYieldForSuzerainRoute.get().size())
        m_axDestinationYieldForSuzerainRoute.edit()[index] = m_axDestinationYieldForSuzerainRoute.get()[index] + xChange;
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
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Trade::ChangeYieldPerFollower(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusPerFollower.get().size())
        m_axYieldBonusPerFollower.edit()[index] += xChange;
}
}
namespace GameCore::Player {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Trade::ChangeExtraWaterRangeRefuel(int iChange) {
    if (!iChange) return;
    m_iExtraWaterRangeRefuel += iChange;
    Reporting::Event::Send(0x39a17bf7u, static_cast<int>(GetPlayer().GetID()));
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
    m_iExtraRouteRange += iChange;
    Reporting::Event::Send(0x39a17bf7u, static_cast<int>(GetPlayer().GetID()));
}
}
namespace GameCore::Player {
inline void Trade::ChangeExtraLandRangeRefuel(int iChange) {
    if (!iChange) return;
    m_iExtraLandRangeRefuel += iChange;
    Reporting::Event::Send(0x39a17bf7u, static_cast<int>(GetPlayer().GetID()));
}
}
