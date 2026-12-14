#include "GameCore/Definition/ScenarioSpecificCommand.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216fa0
void ScenarioSpecificCommand::SetCommandName(const char* commandName) {
    m_CommandName = commandName ? commandName : "";
}

// Linux XP2 RVA 0x2216fc0
void ScenarioSpecificCommand::SetTargetHeuristic(const char* targetHeuristic) {
    if (targetHeuristic) m_TargetHeuristic = targetHeuristic;
    else m_TargetHeuristic.reset();
    m_TargetHeuristicHash = targetHeuristic ? GameCore::Utilities::MakeHash(targetHeuristic) : 0;
}

// Linux XP2 RVA 0x2217040
void ScenarioSpecificCommand::SetTraitName(const char* traitName) {
    m_TraitName = traitName ? traitName : "";
}

// Linux XP2 RVA 0x226dc10
ScenarioSpecificCommand::ScenarioSpecificCommand() = default;

// Linux XP2 RVA 0x22801c0
// Linux XP2 RVA 0x2280200
ScenarioSpecificCommand::~ScenarioSpecificCommand() = default;

// Linux XP2 RVA 0x231e220
void ScenarioSpecificCommand::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
