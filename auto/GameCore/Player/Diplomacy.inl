#pragma once
#include "GameCore/Player/Diplomacy.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/DiplomaticActions.hpp"
#include "AutoVariableString.hpp"
#include "c6elems.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "GameCore/Player/IncursionData.inl"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "AutoVariable/Functions.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "Types/VectorLifetime.inl"
#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/DiplomacyPlayerAccess.inl"
#include "GameCore/Game/Gossip/TurnVisibility.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Player/BannedDiploActionsSpecificCivilizations.hpp"
#include "GameCore/Player/DiploActionPrereqOverride.hpp"
#include "GameCore/Player/DiplomaticCombatModifier.hpp"
#include "GameCore/Player/DiplomaticMovementModifier.hpp"
#include "GameCore/Player/DiploVisibilityAddition.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Diplomacy/Deal/Item/ActionTypes.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Population.inl"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Context/Instance.inl"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/DiplomaticActionReference.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Diplomacy/AI/AiStateInformation.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Trade/Manager.hpp"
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
#include "GameCore/Diplomacy/Statement/MakeDeal.inl"
#include "GameCore/Diplomacy/Statement/MakePeace.hpp"
#include "GameCore/Diplomacy/Statement/OpenBorders.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "GameCore/Diplomacy/Statement/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Statement/Response.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Player/IncursionMadeList.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Player/NotificationID.hpp"
#include "GameCore/Player/PlayerDiploInitParameters.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/PromiseTypes.hpp"
#include "GameCore/Player/PromiseTypeMadeList.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Eras.inl"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Emergency/Instance.inl"
#include "GameCore/BoostSource.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/DiplomacySession.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"
#include "GameCore/Definition/DiplomaticAction_XP2.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Treasury.hpp"
namespace GameCore::Player {
inline void Diplomacy::SetNoOccupationPenalties(bool value) {
    m_bNoOccupationPenalties = value;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceTourismMultiplier(int rate) { m_AllianceTourismMultiplier = rate; }
}
namespace GameCore::Player {
inline void Diplomacy::ChangeNumCitiesLiberated(GameCore::PlayerTypes other, int delta) {
    auto& count = m_iCitiesLiberated.edit()[static_cast<long long>(other)];
    count = int(unsigned(count) + unsigned(delta));
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeNumCitiesRazed(GameCore::PlayerTypes other, int delta) {
    auto& count = m_iCitiesRazed.edit()[static_cast<long long>(other)];
    count = int(unsigned(count) + unsigned(delta));
}
}
namespace GameCore::Player {
inline GameCore::DiplomaticVisibilityTypes Diplomacy::GetVisibilityOn(GameCore::PlayerTypes player) const {
    return m_diplomaticVisibility.get()[static_cast<size_t>(player)];
}
}
namespace GameCore::Player {
inline int Diplomacy::NukesUsedAgainstMe(GameCore::PlayerTypes ePlayer) const {
    return m_iNukesUsedAgainstYou.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeAlliedWarWarmongerDiscount(int iDelta) {
    m_iAlliedWarWarmongerDiscount = m_iAlliedWarWarmongerDiscount.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeJointWarExperienceRange(int iDelta) {
    m_iJointWarExperienceRange = m_iJointWarExperienceRange.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeJointWarPlunderMultiplier(int iDelta) {
    m_iJointWarPlunderMultiplier = m_iJointWarPlunderMultiplier.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetMaxWarmongerPercent(int iValue) {
    m_iMaxWarmongerPercent = iValue;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeEnemyWarWearinessMultiplier(int iDelta) {
    m_iEnemyWarWearinessMultiplier = m_iEnemyWarWearinessMultiplier.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeDomesticWarWearinessMultiplier(int iDelta) {
    m_iDomesticWarWearinessMultiplier = m_iDomesticWarWearinessMultiplier.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeOverallWarWearinessMultiplier(int iDelta) {
    m_iOverallWarWearinessMultiplier = m_iOverallWarWearinessMultiplier.get() + iDelta;
}
}
namespace GameCore::Player {
inline int Diplomacy::GetNumSurpriseWarsDeclared() const {
    return m_iNumSurpriseWarsDeclared.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetTurnLastSurpriseWarInitiated() const {
    return m_iTurnLastSurpriseWarInitiated.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetNumTilesCultureBombed(GameCore::PlayerTypes ePlayer) const {
    return m_iTilesCultureBombed.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int Diplomacy::GetWarmongerModifierWith(GameCore::PlayerTypes ePlayer) const {
    return GetGrievancesFromPlayer(ePlayer);
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeAlliancePointsForCommonEnemyModifier(int iChange) {
    m_iAlliancePointsForCommonEnemyModifier = m_iAlliancePointsForCommonEnemyModifier.get() + iChange;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeAlliancePointsModifier(int iChange) {
    m_iAlliancePointsForModifier = m_iAlliancePointsForModifier.get() + iChange;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeAlliancePointsForTradeModifier(int iChange) {
    m_iAlliancePointsForTradeModifier = m_iAlliancePointsForTradeModifier.get() + iChange;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAlliancesProvideSharedVis(bool bNewValue) {
    m_bAllAlliancesProvideSharedVis = bNewValue;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceCultureMultiplier(int multiplier) {
    m_AllianceCultureMultiplier = multiplier;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceEnvoysIncrease(int multiplier) {
    m_AllianceEnvoysMultiplier = multiplier;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceReligiousPressureIncrease(int multiplier) {
    m_AllianceReligiousPressureMultiplier = multiplier;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceResearchTurns(int turns) {
    m_AllianceResearchTurns = turns;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceScienceMultiplier(int multiplier) {
    m_AllianceScienceMultiplier = multiplier;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceFaithFromCitizens(int multiplier) {
    m_AllianceFaithPerCitizen = multiplier;
}
}
namespace GameCore::Player {
inline int Diplomacy::GetNumWarsDeclared() const {
    return m_iNumWarsDeclared.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetTurnLastWarInitiated() const {
    return m_iTurnLastWarInitiated.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetTurnLastWarReceived() const {
    return m_iTurnLastWarReceived.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetNumCitiesLiberated(GameCore::PlayerTypes ePlayer) const {
    return m_iCitiesLiberated.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int Diplomacy::GetNumCitiesRazed(GameCore::PlayerTypes ePlayer) const {
    return m_iCitiesRazed.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeGrievanceDecayModifier(int iDelta) {
    m_iGrievanceDecayModifier = m_iGrievanceDecayModifier.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeGrievanceGenerationModifier(int iDelta) {
    m_iGrievanceGenerationModifier = m_iGrievanceGenerationModifier.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetGrievanceDecayDisabled(bool bNewValue) {
    m_bGrievanceDecayDisabled = bNewValue;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeFavorPerDelegation(int iNewValue) {
    m_iFavorPerDelegation = m_iFavorPerDelegation.get() + iNewValue;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeFavorPerEmbassy(int iNewValue) {
    m_iFavorPerEmbassy = m_iFavorPerEmbassy.get() + iNewValue;
}
}
namespace GameCore::Player {
inline bool Diplomacy::IsNoOccupationPenalties() const {
    return m_bNoOccupationPenalties.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetOverallWarWearinessMultiplier() const {
    return m_iOverallWarWearinessMultiplier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetEnemyWarWearinessMultiplier() const {
    return m_iEnemyWarWearinessMultiplier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetDomesticWarWearinessMultiplier() const {
    return m_iDomesticWarWearinessMultiplier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetAllianceResearchTurns() const {
    return m_AllianceResearchTurns.get();
}
}
namespace GameCore::Player {
inline bool Diplomacy::IsAlliancesProvideSharedVis() const {
    return m_bAllAlliancesProvideSharedVis.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetAlliancePointsForTradeModifier() const {
    return m_iAlliancePointsForTradeModifier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetAlliancePointsForCommonEnemyModifier() const {
    return m_iAlliancePointsForCommonEnemyModifier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetAlliancePointsModifier() const {
    return m_iAlliancePointsForModifier.get();
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeNumTilesCultureBombed(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_iTilesCultureBombed.edit()[static_cast<size_t>(ePlayer)] += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetWarmongerScalingMultiplier(GameCore::FixedPoint xNewValue) {
    m_xWarmongerScalingMultiplier = xNewValue;
}
}
inline bool GameCore::Player::Diplomacy::CanEnforceBorders() const { return m_bCanEnforceBorders.get(); }
namespace GameCore::Player {
inline void Diplomacy::ChangeBannedDiploActions(AI::DiplomaticActions eAction, int iChange) {
    m_aiBannedDiploActions.edit()[unsigned(eAction)] += iChange;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeYieldPerEmbassy(int iAmount, YieldTypes eYield) {
    if (int(eYield) == -1) return;
    const int index = Definitions::GetYieldDefinitions().Find(unsigned(eYield))->GetCollectionIndex();
    m_aYieldPerEmbassy.edit()[index] = iAmount;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeYieldPerDelegation(int iAmount, YieldTypes eYield) {
    if (int(eYield) == -1) return;
    const int index = Definitions::GetYieldDefinitions().Find(unsigned(eYield))->GetCollectionIndex();
    m_aYieldPerDelegation.edit()[index] = iAmount;
}
}
namespace GameCore::Player {
inline int Diplomacy::GetJointWarExperienceRange() const {
    return m_iJointWarExperienceRange.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetJointWarPlunderMultiplier() const {
    return m_iJointWarPlunderMultiplier.get();
}
}
