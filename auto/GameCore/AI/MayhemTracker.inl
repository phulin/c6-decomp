#pragma once
#include "GameCore/AI/MayhemTracker.hpp"
#include "Platform/JobSet.inl"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include "GameCore/AI/TradeItem.hpp"
#include "GameCore/Congress/Discussion.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Message/Functions.inl"
#include "FixedPointT.inl"
#include "FAutoVariableCopy.inl"
#include "AutoVariable/Functions.hpp"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "AutoVariableString.hpp"
#include "Types/VectorLifetime.inl"
#include "String/BasicT.inl"
#include "GameCore/AI/Lists/Handler.inl"
#include "GameCore/AI/Lists/QueryValue.hpp"
#include "GameCore/AI/GrandStrategic.inl"
#include "GameCore/AI/BoostSupport.inl"
#include "GameCore/AI/TriggeredTreeInfo.inl"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "Platform/Memory.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/BehaviorTree/Functions.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/Lists/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CultureAi.inl"
#include "GameCore/AI/DiplomaticActionEvaluators.hpp"
#include "GameCore/AI/Diplomatic.inl"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.inl"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "GameCore/AI/Research.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/BoostHandler.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/CityEvent.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/Instance.hpp"
#include "Platform/Job.hpp"
#include "Platform/JobID.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/StartingValues.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Serialization/Array.inl"
#include "Serialization/FieldStreams.inl"
namespace GameCore::AI {
inline void MayhemTracker::Reset(GameCore::AI::GlobalAi &) {
    m_currentMayhem = 0.0f;
    Context::Globals::GetLogging()->SetLogFileName(
        AI_MAYHEM_TRACKER, L"AI_MayhemTracker.csv", 0,
        "Game Turn, Event, Attacker, Unit, Defender, Unit, Mayhem, Current Total");
    auto* logging = Context::Globals::GetLogging();
    logging->SetTypeEnabled(AI_MAYHEM_TRACKER, Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}
}
inline float GameCore::AI::MayhemTracker::GetMayhem() const {
    return m_currentMayhem;
}
namespace GameCore::AI {
inline MayhemTracker::MayhemTracker()
    : m_currentMayhem(0.0f) {}
}
namespace GameCore::AI {
}
#include "GameCore/District/Instance.hpp"
namespace GameCore::AI {
inline void MayhemTracker::LogPeace(const Player::Instance* team1, const Player::Instance* team2) {
    const float mayhem = Context::Globals::GetParameters()->MAYHEM_PEACE();
    if (team1->IsBarbarian() || team2->IsBarbarian()) return;
    m_currentMayhem += mayhem;

    if (Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x4be7ead8u))
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f", Context::Globals::GetGame()->GetCurrentGameTurn(),
                     "Make peace", team1->GetID(), "", team2->GetID(), "", mayhem, m_currentMayhem);
}
}
namespace GameCore::AI {
inline AutoVariableString MayhemTracker::toString() const {
    AutoVariableString text;
    text.reserve(0x10);
    text.sprintf("Mayhem: %d", m_currentMayhem);
    return text;
}
}
namespace GameCore::AI {
inline void MayhemTracker::LogCombatEvent(const Unit::Instance* attacker, const Unit::Instance* defender) {
    float mayhem = Context::Globals::GetParameters()->MAYHEM_UNIT_COMBAT();
    const char* description = "Combat";
    if (attacker->IsBarbarian() || defender->IsBarbarian()) {
        mayhem = Context::Globals::GetParameters()->MAYHEM_UNIT_COMBAT_WITH_BARBARIANS();
        description = "Barb Combat";
    }
    m_currentMayhem += mayhem;

    if (Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x4be7ead8u))
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f", Context::Globals::GetGame()->GetCurrentGameTurn(),
                     description, attacker->GetOwner(),
                     Definitions::GetUnitDefinitions().At(static_cast<uint>(attacker->GetType()))->GetUnitType(),
                     defender->GetOwner(),
                     Definitions::GetUnitDefinitions().At(static_cast<uint>(defender->GetType()))->GetUnitType(),
                     mayhem, m_currentMayhem);
}
}
