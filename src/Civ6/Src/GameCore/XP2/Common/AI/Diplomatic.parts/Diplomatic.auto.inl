#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/TradeItem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorEraseRange.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DealItemEval.hpp"
#include "Reconstruction/inc/GameCore/AI/DiploActions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ProposeDealEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/MathAlgorithm_BoundedKnapsack.parts/BoundedKnapsack.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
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
    const int value = m_actionPreference.get().at(static_cast<int>(action));
    return value > 0 ? DiplomaticPreference::FAVORED :
           value < 0 ? DiplomaticPreference::DISFAVORED : DiplomaticPreference::NEUTRAL;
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
