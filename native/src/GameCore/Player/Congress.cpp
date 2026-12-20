#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Manager.hpp"
#include "AutoVariableString.hpp"
#include "GameAttribute.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Congress/ResolutionBuildingTarget.hpp"
#include "GameCore/Congress/ResolutionDistrictTarget.hpp"
#include "GameCore/Congress/ResolutionFeatureTarget.hpp"
#include "GameCore/Congress/ResolutionGovernmentTarget.hpp"
#include "GameCore/Congress/ResolutionGovernorTarget.hpp"
#include "GameCore/Congress/ResolutionGreatPersonClassTarget.hpp"
#include "GameCore/Congress/ResolutionGreatWorkObjectTarget.hpp"
#include "GameCore/Congress/ResolutionMinorCivBonusTarget.hpp"
#include "GameCore/Congress/ResolutionPlayerTarget.hpp"
#include "GameCore/Congress/ResolutionPolicyTarget.hpp"
#include "GameCore/Congress/ResolutionProjectTarget.hpp"
#include "GameCore/Congress/ResolutionReligionTarget.hpp"
#include "GameCore/Congress/ResolutionResourceTarget.hpp"
#include "GameCore/Congress/ResolutionUnitOperationTarget.hpp"
#include "GameCore/Congress/ResolutionUnitPromotionTarget.hpp"
#include "GameCore/Congress/ResolutionYieldTarget.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/IInstance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a65ae0
GameCore::Player::Congress * Congress::Create() { return new Congress; }

// Linux XP2 RVA 0x2a664f0
void Congress::Uninitialize() { m_syncArchive.SetID(UINT32_MAX); }

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x242ad30
int Congress::GetEmergencyMemberFavorModifier() const {
    return m_iEmergencyMemberFavorModifier.get();
}

// Linux XP2 RVA 0x242b8a0
void Congress::ChangeFavorFromGovernmentSlots(int iChange, GameCore::GovernmentSlotTypes eSlot) {
    m_iFavorFromGovernmentSlots.edit()[static_cast<size_t>(eSlot)] += iChange;
}

// Linux XP2 RVA 0x242c010
void Congress::ChangeAllianceFavorMultiplier(int iChange) {
    m_iAllianceFavorMultiplier = m_iAllianceFavorMultiplier.get() + iChange;
}

// Linux XP2 RVA 0x242c1b0
void Congress::ChangeBidCostModifier(int iChange) {
    m_iBidCostModifier = m_iBidCostModifier.get() + iChange;
}

// Linux XP2 RVA 0x242c2e0
void Congress::ChangeEmergencyMemberFavorModifier(int iChange) {
    m_iEmergencyMemberFavorModifier = m_iEmergencyMemberFavorModifier.get() + iChange;
}

// Linux XP2 RVA 0x242c300
void Congress::ChangeEmergencyTargetFavorModifier(int iChange) {
    m_iEmergencyTargetFavorModifier = m_iEmergencyTargetFavorModifier.get() + iChange;
}

// Linux XP2 RVA 0x242c340
void Congress::ChangeExtraFavorPerTurn(int iChange) {
    m_iExtraFavorPerTurn = m_iExtraFavorPerTurn.get() + iChange;
}

// Linux XP2 RVA 0x242c4c0
void Congress::ChangGreatPersonFavorModifier(int iChange) {
    m_iGreatPersonFavorModifier = m_iGreatPersonFavorModifier.get() + iChange;
}

// Linux XP2 RVA 0x242c830
void Congress::ChangeSendInfluenceTokenFavorByBonusType(GameCore::MinorCivBonusTypes eType, int iChange) {
    m_aiInfluenceTokenFavorByType.edit()[static_cast<size_t>(eType)] += iChange;
}

// Linux XP2 RVA 0x242c870
void Congress::ChangeSendTradeRouteFavorByBonusType(GameCore::MinorCivBonusTypes eType, int iChange) {
    m_aiTradeRouteFavorByType.edit()[static_cast<size_t>(eType)] += iChange;
}

// Linux XP2 RVA 0x242c8f0
void Congress::ChangeSuzerainFavorByBonusType(GameCore::MinorCivBonusTypes eType, int iChange) {
    m_aiSuzerainFavorByType.edit()[static_cast<size_t>(eType)] += iChange;
}

// Linux XP2 RVA 0x242c930
void Congress::ChangeSuzerainFavorMultiplier(int iChange) {
    m_iSuzerainFavorMultiplier = m_iSuzerainFavorMultiplier.get() + iChange;
}

// Linux XP2 RVA 0x242c9b0
void Congress::ChangeSendTradeRouteByBonusTypeModifier(GameCore::MinorCivBonusTypes eType, int iChange) {
    m_aiTradeRouteByTypeModifier.edit()[static_cast<size_t>(eType)] += iChange;
}

// Linux XP2 RVA 0x27e3610
int Congress::GetDiplomaticFavorEnteringCongress() const {
    return m_iPlayerFavorEnteringCongress.get();
}

// Linux XP2 RVA 0x2a677a0
int Congress::GetExtraFavorPerTurn() const {
    return m_iExtraFavorPerTurn.get();
}

// Linux XP2 RVA 0x2a677b0
int Congress::GetFavorFromGovernmentSlots(GameCore::GovernmentSlotTypes eSlot) const {
    return m_iFavorFromGovernmentSlots.get()[static_cast<size_t>(eSlot)];
}

// Linux XP2 RVA 0x2ab88b0
int Congress::GetAllianceFavorMultiplier() const {
    return m_iAllianceFavorMultiplier.get();
}

// Linux XP2 RVA 0x2b25b30
int Congress::GetSendInfluenceTokenFavorByBonusType(GameCore::MinorCivBonusTypes eType) const {
    return m_aiInfluenceTokenFavorByType.get()[static_cast<size_t>(eType)];
}

// Linux XP2 RVA 0x2b352b0
int Congress::GetGreatPersonFavorModifier() const {
    return m_iGreatPersonFavorModifier.get();
}

// Linux XP2 RVA 0x2b59780
void Congress::SetLastTurnConsideredCongress(int newTurn) {
    m_iLastTurnConsideredCongress = newTurn;
}

// Linux XP2 RVA 0x2b59790
void Congress::SetCongressCompletedTurn(int congressCompleted) {
    m_iCongressStageCompleted = congressCompleted;
}

// Linux XP2 RVA 0x2be5c60
int Congress::GetEmergencyTargetFavorModifier() const {
    return m_iEmergencyTargetFavorModifier.get();
}

// Linux XP2 RVA 0x2c0d770
int Congress::GetSendTradeRouteByBonusTypeModifier(GameCore::MinorCivBonusTypes eType) const {
    return m_aiTradeRouteByTypeModifier.get()[static_cast<size_t>(eType)];
}

// Linux XP2 RVA 0x2c4f010
int Congress::GetSuzerainFavorMultiplier() const {
    return m_iSuzerainFavorMultiplier.get();
}

// Linux XP2 RVA 0x2c4f020
int Congress::GetSuzerainFavorByBonusType(GameCore::MinorCivBonusTypes eType) const {
    return m_aiSuzerainFavorByType.get()[static_cast<size_t>(eType)];
}

// Linux XP2 RVA 0x2d2af20
int Congress::GetCongressCompletedTurn() const {
    return m_iCongressStageCompleted;
}

// Linux XP2 RVA 0x2d2b2d0
int Congress::GetLastTurnConsideredCongress() const {
    return m_iLastTurnConsideredCongress;
}

// Linux XP2 RVA 0x2dc6c90
int Congress::GetSendTradeRouteFavorByBonusType(GameCore::MinorCivBonusTypes eType) const {
    return m_aiTradeRouteFavorByType.get()[static_cast<size_t>(eType)];
}

// Linux XP2 RVA 0x2a65990
const GameCore::Player::Congress & Congress::Get(GameCore::PlayerTypes ePlayer) {
    return *static_cast<const Congress *>(Manager::GetInstance().GetPlayer(ePlayer).GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a659c0
const GameCore::Player::Congress & Congress::Get(const GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<const Congress *>(pkPlayer->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a659e0
const GameCore::Player::Congress & Congress::Get(const GameCore::Player::IInstance & kPlayer) {
    return *static_cast<const Congress *>(kPlayer.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a65a00
GameCore::Player::Congress & Congress::Edit(GameCore::PlayerTypes ePlayer) {
    return *static_cast<Congress *>(Manager::GetInstance().GetPlayer(ePlayer).EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a65a30
GameCore::Player::Congress & Congress::Edit(GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<Congress *>(pkPlayer->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a65a50
GameCore::Player::Congress & Congress::Edit(GameCore::Player::IInstance & kPlayer) {
    return *static_cast<Congress *>(kPlayer.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c4f0d0
void Congress::StoreDiplomaticFavorEnteringCongress() {
    m_iPlayerFavorEnteringCongress = m_iPlayerFavor.get();
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2037a80
int GameCore::Player::Congress::GetDiplomaticFavor() const { return m_iPlayerFavor.get(); }
