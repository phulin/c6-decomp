#pragma once
#include "GameCore/AI/Control/Contract.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Control/Contract.inl"
#include "FAutoArchive.hpp"
namespace GameCore::AI::Control {
inline IDType Contract::GetOwner() const { return m_owner.get(); }
}
namespace GameCore::AI::Control {
inline Contract::ContractProgress Contract::GetProgress() const { return m_status.get(); }
}
namespace GameCore::AI::Control {
inline FixedPoint Contract::GetPresentValue() const { return m_extraPresentValue.get(); }
}
namespace GameCore::AI::Control {
inline void Contract::SetPresentValue(FixedPoint value) { m_extraPresentValue = value; }
}
namespace GameCore::AI::Control {
inline void Contract::Claim(IDType owner) {
    m_status = ContractProgress::CP_CLAIMED;
    m_owner = owner;
}
}
namespace GameCore::AI::Control {
inline void Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress status) {
    m_status = status;
}
}
namespace GameCore::AI::Control {
inline void Contract::SetEstimate(int estimate) {
    m_timeEstimate = estimate;
}
}
namespace GameCore::AI::Control {
inline void Contract::CompleteContract() {
    m_status = ContractProgress::CP_COMPLETED;
}
}
namespace GameCore::AI::Control {
inline FAutoArchive & Contract::GetAutoArchive() {
    return m_syncArchive;
}
}
namespace GameCore::AI::Control {
inline void Contract::SubmitContract() {
    m_status = ContractProgress::CP_SUBMITTED;
}
}
namespace GameCore::AI::Control {
inline void Contract::MarkContractAccepted() {
    m_status = ContractProgress::CP_ACCEPTED;
}
}
namespace GameCore::AI::Control {
inline void Contract::SetTimeLimit(int limit) {
    m_timeLimit = limit;
}
}
inline int GameCore::AI::Control::Contract::GetPriority() const { return m_priority.get(); }
inline int GameCore::AI::Control::Contract::GetTimeLimit() const { return m_timeLimit.get(); }
inline int GameCore::AI::Control::Contract::TimeEstimate() const { return m_timeEstimate.get(); }
inline GameCore::PlayerTypes GameCore::AI::Control::Contract::GetPlayer() const { return m_player.get(); }
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "GameCore/AI/DistrictDefenses.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/UnitInfo.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "GameCore/AI/BarbarianKnowledge.hpp"
#include "GameCore/AI/BehaviorTree/DataEntry.hpp"
#include "GameCore/AI/BeliefAnalysis.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/AI/CityReligionAnalysis.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/PlayerKnowledge.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "GameCore/AI/TradeItem.hpp"
#include "GameCore/AI/WarKnowledge.hpp"
#include "GameCore/City/FeatureAppealModifier.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "FixedPointT.inl"
#include "Serialization/FieldStreams.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/InvalidID.hpp"
#include "AutoVariable/Functions.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Handle.inl"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/AI/Control/TechResearchContract.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "AutoVariableBodies.hpp"
inline void GameCore::AI::Control::Contract::InitializePostLoad() {
}
namespace GameCore::AI::Control {
inline void Contract::InitArchive() {
    const int32 contractId = (static_cast<unsigned int>(m_contractType) << 16) |
                             (m_id.get() & 0xffffu);
    m_syncArchive.SetID(Player::ComponentID(m_player.get(), contractId, Player::ComponentID::AI_CONTRACT).GetBits());
}
}
namespace GameCore::AI::Control {
inline void Contract::FailContract() { m_status = ContractProgress::CP_FAILED; }
}
namespace GameCore::AI::Control {
inline void Contract::CancelContract() { m_status = ContractProgress::CP_CANCELLED; }
}
namespace GameCore::AI::Control {
inline void Contract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const {
    LogContract<Research>(log, controller);
}
}
namespace GameCore::AI::Control {
inline void Contract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const {
    LogContract<CityBuild>(log, controller);
}
}
namespace GameCore::AI::Control {
inline void Contract::AddHandle() {
    ++m_numHandles;
}
}
namespace GameCore::AI::Control {
inline bool Contract::RemoveHandle() {
    return --m_numHandles == 0;
}
}
