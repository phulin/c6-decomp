#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/BannedDiploActionsSpecificCivilizations.hpp"
#include "GameCore/Player/DiploActionPrereqOverride.hpp"
#include "GameCore/Player/DiplomaticCombatModifier.hpp"
#include "GameCore/Player/DiplomaticMovementModifier.hpp"
#include "GameCore/Player/DiploVisibilityAddition.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/DeclareFriend.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Diplomacy/Statement/Defeat.hpp"
#include "GameCore/Diplomacy/Statement/Delegation.hpp"
#include "GameCore/Diplomacy/Statement/Denounce.hpp"
#include "GameCore/Diplomacy/Statement/Embassy.hpp"
#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
#include "GameCore/Diplomacy/Statement/Greeting.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Diplomacy/Statement/MakeAlliance.hpp"
#include "GameCore/Diplomacy/Statement/MakePeace.hpp"
#include "GameCore/Diplomacy/Statement/OpenBorders.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "GameCore/Diplomacy/Statement/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Statement/Response.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Player/NotificationID.hpp"
#include "GameCore/Player/PlayerDiploInitParameters.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "Localization/String.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2421780
void Diplomacy::SetNoOccupationPenalties(bool value) {
    m_bNoOccupationPenalties.edit() = value;
}

// Linux XP2 RVA 0x2429200
void Diplomacy::SetAllianceTourismMultiplier(int rate) { m_AllianceTourismMultiplier.edit() = rate; }

// Linux XP2 RVA 0x281a2f0
void Diplomacy::ChangeNumCitiesLiberated(GameCore::PlayerTypes other, int delta) {
    auto& count = m_iCitiesLiberated.edit().at(unsigned(other));
    count = int(unsigned(count) + unsigned(delta));
}

// Linux XP2 RVA 0x281a3d0
void Diplomacy::ChangeNumCitiesRazed(GameCore::PlayerTypes other, int delta) {
    auto& count = m_iCitiesRazed.edit().at(unsigned(other));
    count = int(unsigned(count) + unsigned(delta));
}

// Linux XP2 RVA 0x2aac210
void Diplomacy::SetOccupyingOriginalCity(GameCore::PlayerTypes other, bool value) {
    if (unsigned(other) < 64) m_bOccupiesOriginalCity.edit()[unsigned(other)] = value;
}

// Linux XP2 RVA 0x2aaec30
GameCore::AI::DiplomaticStates Diplomacy::GetDiplomaticState(GameCore::PlayerTypes eOtherPlayer) const {
    return static_cast<AI::DiplomaticStates>(m_pPlayer->GetDiplomaticAI().GetDiplomaticStateIndex(eOtherPlayer));
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa0a90
Diplomacy::~Diplomacy() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x206da50
const GameCore::Player::DiplomacyBlackboard & Diplomacy::GetBlackboard() const {
    return m_blackboard.get();
}

// Linux XP2 RVA 0x206dec0
GameCore::DiplomaticVisibilityTypes Diplomacy::GetVisibilityOn(GameCore::PlayerTypes player) const {
    return m_diplomaticVisibility.get()[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x206df80
int Diplomacy::NukesUsedAgainstMe(GameCore::PlayerTypes ePlayer) const {
    return m_iNukesUsedAgainstYou.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2421510
void Diplomacy::ChangeAlliedWarWarmongerDiscount(int iDelta) {
    m_iAlliedWarWarmongerDiscount = m_iAlliedWarWarmongerDiscount.get() + iDelta;
}

// Linux XP2 RVA 0x24216e0
void Diplomacy::ChangeJointWarExperienceRange(int iDelta) {
    m_iJointWarExperienceRange = m_iJointWarExperienceRange.get() + iDelta;
}

// Linux XP2 RVA 0x2421710
void Diplomacy::ChangeJointWarPlunderMultiplier(int iDelta) {
    m_iJointWarPlunderMultiplier = m_iJointWarPlunderMultiplier.get() + iDelta;
}

// Linux XP2 RVA 0x2421750
void Diplomacy::SetMaxWarmongerPercent(int iValue) {
    m_iMaxWarmongerPercent = iValue;
}

// Linux XP2 RVA 0x2423240
void Diplomacy::ChangeEnemyWarWearinessMultiplier(int iDelta) {
    m_iEnemyWarWearinessMultiplier = m_iEnemyWarWearinessMultiplier.get() + iDelta;
}

// Linux XP2 RVA 0x2423260
void Diplomacy::ChangeDomesticWarWearinessMultiplier(int iDelta) {
    m_iDomesticWarWearinessMultiplier = m_iDomesticWarWearinessMultiplier.get() + iDelta;
}

// Linux XP2 RVA 0x2423280
void Diplomacy::ChangeOverallWarWearinessMultiplier(int iDelta) {
    m_iOverallWarWearinessMultiplier = m_iOverallWarWearinessMultiplier.get() + iDelta;
}

// Linux XP2 RVA 0x2423670
int Diplomacy::GetNumSurpriseWarsDeclared() const {
    return m_iNumSurpriseWarsDeclared.get();
}

// Linux XP2 RVA 0x2423680
int Diplomacy::GetTurnLastSurpriseWarInitiated() const {
    return m_iTurnLastSurpriseWarInitiated.get();
}

// Linux XP2 RVA 0x2423810
GameCore::Player::DiplomacyBlackboard & Diplomacy::EditBlackboard() {
    return m_blackboard.edit();
}

// Linux XP2 RVA 0x2425080
int Diplomacy::GetNumTilesCultureBombed(GameCore::PlayerTypes ePlayer) const {
    return m_iTilesCultureBombed.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2426310
int Diplomacy::GetWarmongerModifierWith(GameCore::PlayerTypes ePlayer) const {
    return GetGrievancesFromPlayer(ePlayer);
}

// Linux XP2 RVA 0x24289f0
void Diplomacy::ChangeAlliancePointsForCommonEnemyModifier(int iChange) {
    m_iAlliancePointsForCommonEnemyModifier = m_iAlliancePointsForCommonEnemyModifier.get() + iChange;
}

// Linux XP2 RVA 0x2428a20
void Diplomacy::ChangeAlliancePointsModifier(int iChange) {
    m_iAlliancePointsForModifier = m_iAlliancePointsForModifier.get() + iChange;
}

// Linux XP2 RVA 0x2428a50
void Diplomacy::ChangeAlliancePointsForTradeModifier(int iChange) {
    m_iAlliancePointsForTradeModifier = m_iAlliancePointsForTradeModifier.get() + iChange;
}

// Linux XP2 RVA 0x2428a80
void Diplomacy::SetAlliancesProvideSharedVis(bool bNewValue) {
    m_bAllAlliancesProvideSharedVis = bNewValue;
}

// Linux XP2 RVA 0x2429110
void Diplomacy::SetAllianceCultureMultiplier(int multiplier) {
    m_AllianceCultureMultiplier = multiplier;
}

// Linux XP2 RVA 0x2429140
void Diplomacy::SetAllianceEnvoysIncrease(int multiplier) {
    m_AllianceEnvoysMultiplier = multiplier;
}

// Linux XP2 RVA 0x2429170
void Diplomacy::SetAllianceReligiousPressureIncrease(int multiplier) {
    m_AllianceReligiousPressureMultiplier = multiplier;
}

// Linux XP2 RVA 0x24291a0
void Diplomacy::SetAllianceResearchTurns(int turns) {
    m_AllianceResearchTurns = turns;
}

// Linux XP2 RVA 0x24291d0
void Diplomacy::SetAllianceScienceMultiplier(int multiplier) {
    m_AllianceScienceMultiplier = multiplier;
}

// Linux XP2 RVA 0x2429230
void Diplomacy::SetAllianceFaithFromCitizens(int multiplier) {
    m_AllianceFaithPerCitizen = multiplier;
}

// Linux XP2 RVA 0x2429320
int Diplomacy::GetNumWarsDeclared() const {
    return m_iNumWarsDeclared.get();
}

// Linux XP2 RVA 0x2429330
int Diplomacy::GetTurnLastWarInitiated() const {
    return m_iTurnLastWarInitiated.get();
}

// Linux XP2 RVA 0x2429340
int Diplomacy::GetTurnLastWarReceived() const {
    return m_iTurnLastWarReceived.get();
}

// Linux XP2 RVA 0x2429b10
int Diplomacy::GetNumCitiesLiberated(GameCore::PlayerTypes ePlayer) const {
    return m_iCitiesLiberated.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2429bc0
int Diplomacy::GetNumCitiesRazed(GameCore::PlayerTypes ePlayer) const {
    return m_iCitiesRazed.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x242bd80
void Diplomacy::ChangeGrievanceDecayModifier(int iDelta) {
    m_iGrievanceDecayModifier = m_iGrievanceDecayModifier.get() + iDelta;
}

// Linux XP2 RVA 0x242bdb0
void Diplomacy::ChangeGrievanceGenerationModifier(int iDelta) {
    m_iGrievanceGenerationModifier = m_iGrievanceGenerationModifier.get() + iDelta;
}

// Linux XP2 RVA 0x242d3e0
void Diplomacy::SetGrievanceDecayDisabled(bool bNewValue) {
    m_bGrievanceDecayDisabled = bNewValue;
}

// Linux XP2 RVA 0x242d6e0
void Diplomacy::ChangeFavorPerDelegation(int iNewValue) {
    m_iFavorPerDelegation = m_iFavorPerDelegation.get() + iNewValue;
}

// Linux XP2 RVA 0x242d710
void Diplomacy::ChangeFavorPerEmbassy(int iNewValue) {
    m_iFavorPerEmbassy = m_iFavorPerEmbassy.get() + iNewValue;
}

// Linux XP2 RVA 0x289be70
bool Diplomacy::IsNoOccupationPenalties() const {
    return m_bNoOccupationPenalties.get();
}

// Linux XP2 RVA 0x28e1290
int Diplomacy::GetOverallWarWearinessMultiplier() const {
    return m_iOverallWarWearinessMultiplier.get();
}

// Linux XP2 RVA 0x28e12a0
int Diplomacy::GetEnemyWarWearinessMultiplier() const {
    return m_iEnemyWarWearinessMultiplier.get();
}

// Linux XP2 RVA 0x28e12b0
int Diplomacy::GetDomesticWarWearinessMultiplier() const {
    return m_iDomesticWarWearinessMultiplier.get();
}

// Linux XP2 RVA 0x2910560
GameCore::Player::DiplomacyBlackboard & Diplomacy::GetBlackboard() {
    return m_blackboard.edit();
}

// Linux XP2 RVA 0x2988100
int Diplomacy::GetAllianceResearchTurns() const {
    return m_AllianceResearchTurns.get();
}

// Linux XP2 RVA 0x2988420
bool Diplomacy::IsAlliancesProvideSharedVis() const {
    return m_bAllAlliancesProvideSharedVis.get();
}

// Linux XP2 RVA 0x2988790
int Diplomacy::GetAlliancePointsForTradeModifier() const {
    return m_iAlliancePointsForTradeModifier.get();
}

// Linux XP2 RVA 0x29887a0
int Diplomacy::GetAlliancePointsForCommonEnemyModifier() const {
    return m_iAlliancePointsForCommonEnemyModifier.get();
}

// Linux XP2 RVA 0x29887c0
int Diplomacy::GetAlliancePointsModifier() const {
    return m_iAlliancePointsForModifier.get();
}

// Linux XP2 RVA 0x2988960
bool Diplomacy::IsGrievanceDecayDisabled() const {
    return m_bGrievanceDecayDisabled.get();
}

// Linux XP2 RVA 0x2988a10
int Diplomacy::GetGrievanceDecayModifier() const {
    return m_iGrievanceDecayModifier.get();
}

// Linux XP2 RVA 0x2aa73f0
bool Diplomacy::HasCityConvertedBy(GameCore::PlayerTypes ePlayer) const {
    return m_bConvertedCity.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2aa86f0
bool Diplomacy::HasDelegationAt(GameCore::PlayerTypes ePlayer) const {
    return m_bHasDelegation.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2aa8710
bool Diplomacy::HasEmbassyAt(GameCore::PlayerTypes ePlayer) const {
    return m_bHasEmbassy.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2aaa100
bool Diplomacy::HadFriendlyMeeting(GameCore::PlayerTypes ePlayer) const {
    return m_bHadFriendlyMeeting.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2aaa120
void Diplomacy::SetHadFriendlyMeeting(GameCore::PlayerTypes ePlayer, bool bNewValue) {
    m_bHadFriendlyMeeting.edit()[static_cast<size_t>(ePlayer)] = bNewValue;
}

// Linux XP2 RVA 0x2aaae60
int Diplomacy::GetDenouncedTurn(GameCore::PlayerTypes ePlayer) const {
    return m_iDenounced.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2ab7400
int Diplomacy::GetGrievanceGenerationModifier() const {
    return m_iGrievanceGenerationModifier.get();
}

// Linux XP2 RVA 0x2ab7420
int Diplomacy::GetMaxWarmongerPercent() const {
    return m_iMaxWarmongerPercent.get();
}

// Linux XP2 RVA 0x2ab76e0
void Diplomacy::SetVisibilitySource(GameCore::PlayerTypes player, int newSrc) {
    m_visibilitySource.edit()[static_cast<size_t>(player)] = static_cast<DiplomaticVisibilitySources>(newSrc);
}

// Linux XP2 RVA 0x2ab7710
GameCore::DiplomaticVisibilitySources Diplomacy::GetVisibilitySource(GameCore::PlayerTypes player) const {
    return m_visibilitySource.get()[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2ab8a90
int Diplomacy::GetJointWarExperienceRange() const {
    return m_iJointWarExperienceRange.get();
}

// Linux XP2 RVA 0x2ab8aa0
int Diplomacy::GetJointWarPlunderMultiplier() const {
    return m_iJointWarPlunderMultiplier.get();
}

// Linux XP2 RVA 0x2ab8ad0
int Diplomacy::GetFavorPerDelegation() const {
    return m_iFavorPerDelegation.get();
}

// Linux XP2 RVA 0x2ab8ae0
int Diplomacy::GetFavorPerEmbassy() const {
    return m_iFavorPerEmbassy.get();
}

// Linux XP2 RVA 0x2be5b50
void Diplomacy::ChangeNumTilesCultureBombed(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_iTilesCultureBombed.edit()[static_cast<size_t>(ePlayer)] += iDelta;
}

// Linux XP2 RVA 0x2428e40
void Diplomacy::SetWarmongerScalingMultiplier(GameCore::FixedPoint xNewValue) {
    m_xWarmongerScalingMultiplier = xNewValue;
}

// Linux XP2 RVA 0x2aa7290
bool Diplomacy::HasDenounced(GameCore::PlayerTypes ePlayer) const {
    return m_iDenounced.get()[static_cast<size_t>(ePlayer)] >= 0;
}

// Linux XP2 RVA 0x2aa7410
bool Diplomacy::IsOccupyingOriginalCity(GameCore::PlayerTypes ePlayer) const {
    const auto index = static_cast<unsigned>(ePlayer);
    return index < static_cast<unsigned>(PlayerTypes::MAX_PLAYERS) ? m_bOccupiesOriginalCity.get()[index] : 0;
}

// Linux XP2 RVA 0x2aa7920
void Diplomacy::NeverMakePeaceWith(GameCore::PlayerTypes eRecipient) {
    EditPlayer().GetDiplomaticAI().SetExcludedItem(eRecipient, 0x8bbf84ccu, 0x209afa81u);
}

// Linux XP2 RVA 0x2aa7950
bool Diplomacy::IsDiplomaticActionValidIgnoringNotifications(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eTargetPlayer, bool forcePathUpdate, bool assumeDenouncement, bool assumeCorrectState, ::Data::TypedVariantMap * pkResults) const {
    return IsDiplomaticActionValid(action, eTargetPlayer, false, assumeDenouncement, assumeCorrectState, pkResults, false);
}

// Linux XP2 RVA 0x2aaae30
void Diplomacy::ResetDenouncement(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != PlayerTypes::NO_PLAYER) m_iDenounced.edit()[static_cast<size_t>(ePlayer)] = -1;
}

// Linux XP2 RVA 0x2aac1a0
int Diplomacy::GetLastTurnOfferedDeal(GameCore::PlayerTypes ePlayer) const {
    const auto index = static_cast<unsigned>(ePlayer);
    return index < static_cast<unsigned>(PlayerTypes::MAX_PLAYERS) ? m_iOfferedDeal.get()[index] : 0;
}

// Linux XP2 RVA 0x2aac1f0
int Diplomacy::GetWarWearinessFrom(GameCore::PlayerTypes ePlayer) const {
    const auto index = static_cast<unsigned>(ePlayer);
    return index < static_cast<unsigned>(PlayerTypes::MAX_PLAYERS) ? m_iWarWeariness.get()[index] : 0;
}

// Linux XP2 RVA 0x2aae9b0
void Diplomacy::AddDynamicVisibility(int iValue, GameCore::DiplomaticVisibilitySources eSource, GameCore::DiplomaticSourceTypes eSourceType) {
    const DiploVisibilityAddition entry{iValue, eSource, eSourceType};
    m_aDynamicBonuses.edit().push_back(entry);
}

// Linux XP2 RVA 0x2aaf630
void Diplomacy::AddDiplomaticMovementModifier(GameCore::DiplomaticYieldSources eSource, int iTurnsActive, int iExtraMoves) {
    const DiplomaticMovementModifier entry{eSource, iTurnsActive, iExtraMoves};
    m_aDiplomaticMovementModifiers.edit().push_back(entry);
}

// Linux XP2 RVA 0x2aaf780
void Diplomacy::AddDiplomaticCombatModifier(GameCore::DiplomaticYieldSources eSource, int iTurnsActive, int iCombatBonus, bool bReligiousOnly) {
    const DiplomaticCombatModifier entry{eSource, iTurnsActive, iCombatBonus, bReligiousOnly};
    m_aDiplomaticCombatModifiers.edit().push_back(entry);
}

// Linux XP2 RVA 0x2aaf7c0
void Diplomacy::AddDiploActionPrereqOverride(GameCore::AI::DiplomaticActions eAction, GameCore::CivicTypes eCivic, GameCore::TechTypes eTech) {
    const DiploActionPrereqOverride entry{eAction, eCivic, eTech};
    m_aDiploActionOverrides.edit().push_back(entry);
}

// Linux XP2 RVA 0x2aaf7f0
void Diplomacy::AddBannedDiploActionsSpecificCivilizations(GameCore::AI::DiplomaticActions eAction, GameCore::CivilizationTypes eCiv) {
    const BannedDiploActionsSpecificCivilizations entry{eAction, eCiv};
    m_aBannedDiploActionsSpecificCivilizations.edit().push_back(entry);
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2166c40
bool GameCore::Player::Diplomacy::CanEnforceBorders() const { return m_bCanEnforceBorders.get(); }
