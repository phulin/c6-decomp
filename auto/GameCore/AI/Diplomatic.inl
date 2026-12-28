#pragma once
#include "GameCore/AI/Diplomatic.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Diplomatic.inl"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Diplomacy/Action/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.inl"
#include "GameCore/Diplomacy/Deal/Item/Instance.inl"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/Diplomacy/Deal/Item/Types.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/AI/ActionEvalVector.inl"
#include "GameCore/AI/TradeItem.hpp"
#include "GameCore/AI/TradeItem.inl"
#include "GameCore/Definition/DiplomaticAction.inl"
#include "c6elems.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/NodeDefinition.hpp"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include "GameCore/Congress/Discussion.hpp"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Player/CityResource.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "FixedPointT.inl"
#include "RecycledIDContainer.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorEraseRange.inl"
#include "String/BasicT.hpp"
#include "FAutoVariableCopy.inl"
#include "AutoVariable/Functions.hpp"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/AI/DiplomaticEvaluators.inl"
#include "GameCore/AI/DiplomaticActionHandler.inl"
#include "GameCore/AI/DiplomaticState.inl"
#include "GameCore/AI/StateVector.inl"
#include "FAutoArchive.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/Control/Handle.inl"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/DealItemEval.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/GlobalAi.inl"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/ProposeDealEvaluator.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/BoundedKnapsack.inl"
#include "GameCore/AI/TradeItemDesirability.hpp"
#include "GameCore/AI/PlayerKnowledge.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Diplomacy/Deal/InstancePlayers.inl"
#include "GameCore/Diplomacy/Deal/InstanceProposal.inl"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.inl"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/Diplomacy.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/InstanceResources.inl"
#include "GameCore/Player/TreasuryAccess.inl"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/IModifier.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IRequirementDefinition.hpp"
#include "GameEffects/IRequirementSetDefinition.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Validation.hpp"
#include "Localization/String.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/WarKnowledge.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Espionage.hpp"
inline bool GameCore::AI::Diplomatic::GetTradeWithHuman() const {
    return m_tradeWithHuman;
}
namespace GameCore::AI {
inline void Diplomatic::OnPlayerIntroduced(const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes) {}
}
namespace GameCore::AI {
inline void Diplomatic::ChangePartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, bool close) {
    if (action != static_cast<DiplomaticActions>(-1)) m_closedPartnerAction.edit()[int(opponent)][int(action)] = close;
}
}
namespace GameCore::AI {
inline const GameCore::Player::Instance * Diplomatic::GetPlayer() const {
    return m_pPlayer;
}
}
namespace GameCore::AI {
inline GameCore::AI::DiplomaticPreference Diplomatic::GetAllianceDesirability(GameCore::AllianceTypes alliance) const {
    return alliance == static_cast<AllianceTypes>(-1) ? DiplomaticPreference::NEUTRAL : m_favoredAlliances[int(alliance)];
}
}
namespace GameCore::AI {
inline void Diplomatic::ClearRequestedItems() {
    m_requestedItems.edit().clear();
}
}
namespace GameCore::AI {
inline const ::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> > & Diplomatic::GetInfluenceModifiers() const {
    return m_influenceModifiers;
}
}
inline GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void> & GameCore::AI::Diplomatic::EditAlliancePreferences() { return m_favoredAlliances; }
inline int GameCore::AI::Diplomatic::GetNumMajorsMet() const { return m_numMajorsMet.get(); }
inline const GameCore::AI::ActionEvalVector & GameCore::AI::Diplomatic::GetDiploActionEvaluators() const { return m_diploActionEvaluator.get(); }
inline bool GameCore::AI::Diplomatic::HasAnalyzedDiplomaticRelations() const { return m_doneOffTurn.get(); }
namespace GameCore::AI {
inline bool Diplomatic::IsMajorThreat(GameCore::PlayerTypes opponent) const {
    return m_playerMajorThreats.get()[int(opponent)];
}
}
namespace GameCore::AI {
inline void Diplomatic::TrackTradedFavor(int favorAmt) {
    m_favorTradedThisTurn = int(unsigned(m_favorTradedThisTurn.get()) + unsigned(favorAmt));
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint Diplomatic::GetTrustValue(GameCore::PlayerTypes opponent) const {
    return m_playerTrusts.get()[int(opponent)];
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint Diplomatic::GetThreatValue(GameCore::PlayerTypes opponent) const {
    return m_playerThreats.get()[int(opponent)];
}
}
namespace GameCore::AI {
inline bool Diplomatic::GetPartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const {
    return action != static_cast<DiplomaticActions>(-1) && m_closedPartnerAction.get().at(int(opponent))[int(action)];
}
}
namespace GameCore::AI {
inline void Diplomatic::AdjustTrustValue(GameCore::PlayerTypes opponent, GameCore::FixedPoint value) {
    m_playerTrusts.edit()[int(opponent)] += value;
}
}
namespace GameCore::AI {
inline GameCore::AI::DiplomaticPreference Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions action) const {
    if (action == static_cast<DiplomaticActions>(-1)) return DiplomaticPreference::NEUTRAL;
    if (m_actionPreference.get().at(static_cast<int>(action)) > 0)
        return DiplomaticPreference::FAVORED;
    if (m_actionPreference.get().at(static_cast<int>(action)) < 0)
        return DiplomaticPreference::DISFAVORED;
    return DiplomaticPreference::NEUTRAL;
}
}
namespace GameCore::AI {
inline void Diplomatic::SetExcludedItem(GameCore::PlayerTypes otherPlayer, uint itemType, uint itemSubtype) {
    GameCore::AI::TradeItem item;
    item.OtherPlayer = otherPlayer;
    item.ItemType = itemType;
    item.ItemSubType = itemSubtype;
    m_excludedItems.edit().push_back(item);
}
}
namespace GameCore::AI {
inline bool Diplomatic::IsItemExcluded(GameCore::PlayerTypes otherPlayer, unsigned int itemType, unsigned int itemSubtype) const {
    const auto& items = m_excludedItems.get();
    const auto excluded = std::find_if(items.begin(), items.end(),
        // Linux XP2 RVA 0x2069900
        [otherPlayer, itemType, itemSubtype](const TradeItem& item) {
            return item.OtherPlayer == otherPlayer && item.ItemType == itemType && item.ItemSubType == itemSubtype;
        });
    return excluded != items.end();
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint Diplomatic::GetTradeDiscountValue(GameCore::PlayerTypes opponent) const {
    FixedPoint baseDiscount = m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount();
    return baseDiscount * std::max(
        FixedPoint(3) - GetTrustValue(opponent) * FixedPoint(0.05f), FixedPoint(1));
}
}
namespace GameCore::AI {
inline void Diplomatic::ClearExcludedItem(GameCore::PlayerTypes otherPlayer, uint itemType, uint itemSubtype) {
    m_excludedItems.edit().erase(
        std::remove_if(m_excludedItems.edit().begin(), m_excludedItems.edit().end(),
                       // Linux XP2 RVA 0x2069920
                       [=](const TradeItem& item) {
                           return item.OtherPlayer == otherPlayer && item.ItemType == itemType &&
                                  item.ItemSubType == itemSubtype;
                       }),
        m_excludedItems.edit().end());
}
}
namespace GameCore::AI {
inline void Diplomatic::PostAutoArchiveCreate(GameCore::Player::Instance * owner) {
    InitArchive();
    m_pPlayer = owner;
}
}
inline int GameCore::AI::Diplomatic::GetFavorTradedThisTurn() const { return m_favorTradedThisTurn.get(); }
namespace GameCore::AI {
inline bool Diplomatic::WantsToBefriend(GameCore::PlayerTypes player) const {
    return player == m_bestPotentialFriend.get();
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint Diplomatic::GetMinimalForceStrengthToWatch() const {
    return m_minForceToNotice.get();
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint Diplomatic::GetMinimalForceStrengthToWorry() const {
    return m_minTroublingForce.get();
}
}
namespace GameCore::AI {
inline int Diplomatic::GetDiplomaticScore(GameCore::PlayerTypes player) const {
    return m_diplomaticScores.get()[int(player)].AsInt();
}
}
namespace GameCore::AI {
inline int Diplomatic::GetKnownDiplomaticScore(GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes vis) const {
    return m_visibleScores.get()[int(vis)][int(player)].AsInt();
}
}
