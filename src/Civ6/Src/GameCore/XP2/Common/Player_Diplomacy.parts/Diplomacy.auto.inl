#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/IncursionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareWar.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Defeat.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Delegation.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Denounce.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Embassy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_FirstMeeting.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Greeting.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.parts/MakeDeal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakePeace.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_OpenBorders.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_ProposeAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_RenewAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Response.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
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
    auto& count = m_iCitiesLiberated.edit()[static_cast<std::int64_t>(other)];
    count = int(unsigned(count) + unsigned(delta));
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeNumCitiesRazed(GameCore::PlayerTypes other, int delta) {
    auto& count = m_iCitiesRazed.edit()[static_cast<std::int64_t>(other)];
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
    m_iAlliedWarWarmongerDiscount += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeJointWarExperienceRange(int iDelta) {
    m_iJointWarExperienceRange += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeJointWarPlunderMultiplier(int iDelta) {
    m_iJointWarPlunderMultiplier += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetMaxWarmongerPercent(int iValue) {
    m_iMaxWarmongerPercent = iValue;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeEnemyWarWearinessMultiplier(int iDelta) {
    m_iEnemyWarWearinessMultiplier += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeDomesticWarWearinessMultiplier(int iDelta) {
    m_iDomesticWarWearinessMultiplier += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeOverallWarWearinessMultiplier(int iDelta) {
    m_iOverallWarWearinessMultiplier += iDelta;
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
    m_iAlliancePointsForCommonEnemyModifier += iChange;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeAlliancePointsModifier(int iChange) {
    m_iAlliancePointsForModifier += iChange;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeAlliancePointsForTradeModifier(int iChange) {
    m_iAlliancePointsForTradeModifier += iChange;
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
    m_iGrievanceDecayModifier += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeGrievanceGenerationModifier(int iDelta) {
    m_iGrievanceGenerationModifier += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetGrievanceDecayDisabled(bool bNewValue) {
    m_bGrievanceDecayDisabled = bNewValue;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeFavorPerDelegation(int iNewValue) {
    m_iFavorPerDelegation += iNewValue;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeFavorPerEmbassy(int iNewValue) {
    m_iFavorPerEmbassy += iNewValue;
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
inline int Diplomacy::GetJointWarExperienceRange() const {
    return m_iJointWarExperienceRange.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetJointWarPlunderMultiplier() const {
    return m_iJointWarPlunderMultiplier.get();
}
}
namespace GameCore::Player {
inline GameCore::AI::DiplomaticStates Diplomacy::GetDiplomaticState(GameCore::PlayerTypes eOtherPlayer) const {
    return static_cast<AI::DiplomaticStates>(m_pPlayer->GetDiplomaticAI().GetDiplomaticStateIndex(eOtherPlayer));
}
}
namespace GameCore::Player {
inline int Diplomacy::GetGrievanceGenerationModifier() const {
    return m_iGrievanceGenerationModifier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetMaxWarmongerPercent() const {
    return m_iMaxWarmongerPercent.get();
}
}
namespace GameCore::Player {
inline void Diplomacy::SetVisibilitySource(GameCore::PlayerTypes player, int newSrc) {
    m_visibilitySource.edit()[static_cast<size_t>(player)] = static_cast<DiplomaticVisibilitySources>(newSrc);
}
}
namespace GameCore::Player {
inline GameCore::DiplomaticVisibilitySources Diplomacy::GetVisibilitySource(GameCore::PlayerTypes player) const {
    return m_visibilitySource.get()[static_cast<size_t>(player)];
}
}
namespace GameCore::Player {
inline int Diplomacy::GetFavorPerDelegation() const {
    return m_iFavorPerDelegation.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetFavorPerEmbassy() const {
    return m_iFavorPerEmbassy.get();
}
}
namespace GameCore::Player {
inline void Diplomacy::NeverMakePeaceWith(GameCore::PlayerTypes eRecipient) {
    EditPlayer().GetDiplomaticAI().SetExcludedItem(eRecipient, 0x8bbf84ccu, 0x209afa81u);
}
}
namespace GameCore::Player {
inline bool Diplomacy::IsDiplomaticActionValidIgnoringNotifications(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eTargetPlayer, bool forcePathUpdate, bool assumeDenouncement, bool assumeCorrectState, ::Data::TypedVariantMap * pkResults) const {
    return IsDiplomaticActionValid(action, eTargetPlayer, false, assumeDenouncement, assumeCorrectState, pkResults, false);
}
}
namespace GameCore::Player {
inline void Diplomacy::RemoveDynamicVisibility(DiplomaticVisibilitySources source) {
    eastl::vector<DiploVisibilityAddition, eastl::allocator> dynamicBonuses;
    dynamicBonuses = m_aDynamicBonuses.get();
    m_aDynamicBonuses.edit().clear();
    auto bonus = dynamicBonuses.begin();
    while (bonus != dynamicBonuses.end()) {
        if (bonus->m_eSource != source) m_aDynamicBonuses.edit().push_back(*bonus);
        ++bonus;
    }
}
}
namespace GameCore::Player {
inline int Diplomacy::GetYieldPerEmbassy(YieldTypes eYield) const {
    if (int(eYield) == -1) return 0;
    const auto* yield = Definitions::GetYieldDefinitions().Find(unsigned(eYield));
    const int index = yield->GetCollectionIndex();
    return m_aYieldPerEmbassy.get()[index];
}
}
namespace GameCore::Player {
inline int Diplomacy::GetYieldPerDelegation(YieldTypes eYield) const {
    if (int(eYield) == -1) return 0;
    const auto* yield = Definitions::GetYieldDefinitions().Find(unsigned(eYield));
    const int index = yield->GetCollectionIndex();
    return m_aYieldPerDelegation.get()[index];
}
}
namespace GameCore::Player {
inline int Diplomacy::GetNumPlayersMet() const {
    int count = 0;
    for (const auto* player : Manager::GetInstance().GetAlive())
        if (player->GetID() != GetPlayer().GetID() && HasMet(player->GetID()) && !player->IsBarbarian()) ++count;
    return count;
}
}
namespace GameCore::Player {
inline int Diplomacy::CalculateYieldPerEmbassy(YieldTypes eYield) const {
    if (int(eYield) == -1) return 0;
    const int index = Definitions::GetYieldDefinitions().Find(unsigned(eYield))->GetCollectionIndex();
    const int rate = GetYieldPerEmbassy(YieldTypes(index));
    if (rate <= 0) return 0;
    int count = 0;
    const auto& players = Manager::GetInstance().GetAliveMajors();
    const auto begin = players.begin();
    const auto end = players.end();
    for (auto it = begin; it != end; ++it)
        if ((*it)->GetID() != GetPlayer().GetID() && (*it)->GetDiplomacy().HasEmbassyAt(GetPlayer().GetID()))
            ++count;
    return count * rate;
}
}
namespace GameCore::Player {
inline int Diplomacy::CalculateFavorPerEmbassy() const {
    const int rate = GetFavorPerEmbassy();
    if (rate <= 0) return 0;
    int count = 0;
    const auto& players = Manager::GetInstance().GetAliveMajors();
    const auto begin = players.begin();
    const auto end = players.end();
    for (auto it = begin; it != end; ++it)
        if ((*it)->GetID() != GetPlayer().GetID() && (*it)->GetDiplomacy().HasEmbassyAt(GetPlayer().GetID()))
            ++count;
    return count * rate;
}
}
namespace GameCore::Player {
inline int Diplomacy::CalculateYieldPerDelegation(YieldTypes eYield) const {
    if (int(eYield) == -1) return 0;
    const int index = Definitions::GetYieldDefinitions().Find(unsigned(eYield))->GetCollectionIndex();
    const int rate = GetYieldPerDelegation(YieldTypes(index));
    if (rate <= 0) return 0;
    int count = 0;
    const auto& players = Manager::GetInstance().GetAliveMajors();
    const auto begin = players.begin();
    const auto end = players.end();
    for (auto it = begin; it != end; ++it)
        if ((*it)->GetID() != GetPlayer().GetID() && (*it)->GetDiplomacy().HasDelegationAt(GetPlayer().GetID()))
            ++count;
    return count * rate;
}
}
namespace GameCore::Player {
inline int Diplomacy::CalculateFavorPerDelegation() const {
    const int rate = GetFavorPerDelegation();
    if (rate <= 0) return 0;
    int count = 0;
    const auto& players = Manager::GetInstance().GetAliveMajors();
    const auto begin = players.begin();
    const auto end = players.end();
    for (auto it = begin; it != end; ++it)
        if ((*it)->GetID() != GetPlayer().GetID() && (*it)->GetDiplomacy().HasDelegationAt(GetPlayer().GetID()))
            ++count;
    return count * rate;
}
}
namespace GameCore::Player {
inline bool Diplomacy::GetDiploActionPrereqOverride(AI::DiplomaticActions action,
                                             CivicTypes& civic, TechTypes& technology) const {
    for (const auto& override : m_aDiploActionOverrides.get()) {
        if (override.m_eDiploAction != action) continue;
        civic = override.m_eCivicType;
        technology = override.m_eTechType;
        return true;
    }
    return false;
}
}
