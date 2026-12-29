#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
namespace GameCore::Player {
inline int Congress::GetEmergencyMemberFavorModifier() const {
    return m_iEmergencyMemberFavorModifier.get();
}
}
namespace GameCore::Player {
inline void Congress::ChangeFavorFromGovernmentSlots(int iChange, GameCore::GovernmentSlotTypes eSlot) {
    m_iFavorFromGovernmentSlots.edit()[static_cast<size_t>(eSlot)] += iChange;
}
}
namespace GameCore::Player {
inline void Congress::ChangeAllianceFavorMultiplier(int iChange) {
    m_iAllianceFavorMultiplier += iChange;
}
}
namespace GameCore::Player {
inline void Congress::ChangeBidCostModifier(int iChange) {
    m_iBidCostModifier += iChange;
}
}
namespace GameCore::Player {
inline void Congress::ChangeEmergencyMemberFavorModifier(int iChange) {
    m_iEmergencyMemberFavorModifier += iChange;
}
}
namespace GameCore::Player {
inline void Congress::ChangeEmergencyTargetFavorModifier(int iChange) {
    m_iEmergencyTargetFavorModifier += iChange;
}
}
namespace GameCore::Player {
inline void Congress::ChangeExtraFavorPerTurn(int iChange) {
    m_iExtraFavorPerTurn += iChange;
}
}
namespace GameCore::Player {
inline void Congress::ChangGreatPersonFavorModifier(int iChange) {
    m_iGreatPersonFavorModifier += iChange;
}
}
namespace GameCore::Player {
inline void Congress::ChangeSendInfluenceTokenFavorByBonusType(GameCore::MinorCivBonusTypes eType, int iChange) {
    m_aiInfluenceTokenFavorByType.edit()[static_cast<size_t>(eType)] += iChange;
}
}
namespace GameCore::Player {
inline void Congress::ChangeSendTradeRouteFavorByBonusType(GameCore::MinorCivBonusTypes eType, int iChange) {
    m_aiTradeRouteFavorByType.edit()[static_cast<size_t>(eType)] += iChange;
}
}
namespace GameCore::Player {
inline void Congress::ChangeSuzerainFavorByBonusType(GameCore::MinorCivBonusTypes eType, int iChange) {
    m_aiSuzerainFavorByType.edit()[static_cast<size_t>(eType)] += iChange;
}
}
namespace GameCore::Player {
inline void Congress::ChangeSuzerainFavorMultiplier(int iChange) {
    m_iSuzerainFavorMultiplier += iChange;
}
}
namespace GameCore::Player {
inline void Congress::ChangeSendTradeRouteByBonusTypeModifier(GameCore::MinorCivBonusTypes eType, int iChange) {
    m_aiTradeRouteByTypeModifier.edit()[static_cast<size_t>(eType)] += iChange;
}
}
namespace GameCore::Player {
inline int Congress::GetAllianceFavorMultiplier() const {
    return m_iAllianceFavorMultiplier.get();
}
}
namespace GameCore::Player {
inline int Congress::GetSendInfluenceTokenFavorByBonusType(GameCore::MinorCivBonusTypes eType) const {
    return m_aiInfluenceTokenFavorByType.get()[static_cast<size_t>(eType)];
}
}
namespace GameCore::Player {
inline int Congress::GetGreatPersonFavorModifier() const {
    return m_iGreatPersonFavorModifier.get();
}
}
namespace GameCore::Player {
inline void Congress::SetLastTurnConsideredCongress(int newTurn) {
    m_iLastTurnConsideredCongress = newTurn;
}
}
namespace GameCore::Player {
inline void Congress::SetCongressCompletedTurn(int congressCompleted) {
    m_iCongressStageCompleted = congressCompleted;
}
}
namespace GameCore::Player {
inline int Congress::GetEmergencyTargetFavorModifier() const {
    return m_iEmergencyTargetFavorModifier.get();
}
}
namespace GameCore::Player {
inline int Congress::GetSendTradeRouteByBonusTypeModifier(GameCore::MinorCivBonusTypes eType) const {
    return m_aiTradeRouteByTypeModifier.get()[static_cast<size_t>(eType)];
}
}
namespace GameCore::Player {
inline int Congress::GetSuzerainFavorMultiplier() const {
    return m_iSuzerainFavorMultiplier.get();
}
}
namespace GameCore::Player {
inline int Congress::GetSuzerainFavorByBonusType(GameCore::MinorCivBonusTypes eType) const {
    return m_aiSuzerainFavorByType.get()[static_cast<size_t>(eType)];
}
}
namespace GameCore::Player {
inline int Congress::GetCongressCompletedTurn() const {
    return m_iCongressStageCompleted;
}
}
namespace GameCore::Player {
inline int Congress::GetLastTurnConsideredCongress() const {
    return m_iLastTurnConsideredCongress;
}
}
namespace GameCore::Player {
inline int Congress::GetSendTradeRouteFavorByBonusType(GameCore::MinorCivBonusTypes eType) const {
    return m_aiTradeRouteFavorByType.get()[static_cast<size_t>(eType)];
}
}
namespace GameCore::Player {
inline void Congress::StoreDiplomaticFavorEnteringCongress() {
    CopyAssignment(m_iPlayerFavorEnteringCongress, m_iPlayerFavor.get());
}
}
namespace GameCore::Player {
inline int Congress::GetDiplomaticFavorEnteringCongress() const {
    return m_iPlayerFavorEnteringCongress.get();
}
}
namespace GameCore::Player {
inline int Congress::GetExtraFavorPerTurn() const {
    return m_iExtraFavorPerTurn.get();
}
}
namespace GameCore::Player {
inline int Congress::GetFavorFromGovernmentSlots(GameCore::GovernmentSlotTypes eSlot) const {
    return m_iFavorFromGovernmentSlots.get()[static_cast<size_t>(eSlot)];
}
}
