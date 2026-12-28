#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ScenarioSpecificCommand.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/ScenarioSpecificCommand.cpp.h"





namespace GameCore::Definition {



// Linux XP2 RVA 0x2216fc0
void ScenarioSpecificCommand::SetTargetHeuristic(const char * targetHeuristic) {
    if (targetHeuristic) {
        m_TargetHeuristic = targetHeuristic;
        m_TargetHeuristicHash = GameCore::Utilities::MakeHash(targetHeuristic);
    } else {
        m_TargetHeuristic.Clear();
        m_TargetHeuristicHash = 0;
    }
}







} // namespace GameCore::Definition
