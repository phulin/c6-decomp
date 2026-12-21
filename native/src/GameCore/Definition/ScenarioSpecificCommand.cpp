#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ScenarioSpecificCommand.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x226dc90
void GameCore::Definition::ScenarioSpecificCommand::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x23028d0
void GameCore::Definition::ScenarioSpecificCommand::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216fa0
void ScenarioSpecificCommand::SetCommandName(const char * commandName) {
    if (commandName) {
        m_CommandName = commandName;
    } else {
        m_CommandName.Empty();
    }
}

// Linux XP2 RVA 0x2216fc0
void ScenarioSpecificCommand::SetTargetHeuristic(const char * targetHeuristic) {
    if (targetHeuristic) m_TargetHeuristic = targetHeuristic;
    else m_TargetHeuristic.Clear();
    m_TargetHeuristicHash = targetHeuristic ? GameCore::Utilities::MakeHash(targetHeuristic) : 0;
}

// Linux XP2 RVA 0x2217040
void ScenarioSpecificCommand::SetTraitName(const char * traitName) {
    if (traitName) {
        m_TraitName = traitName;
    } else {
        m_TraitName.Empty();
    }
}

// Linux XP2 RVA 0x231e220
void ScenarioSpecificCommand::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x226dc10
ScenarioSpecificCommand::ScenarioSpecificCommand() = default;

// Linux XP2 RVA 0x22801c0
// Linux XP2 RVA 0x2280200
ScenarioSpecificCommand::~ScenarioSpecificCommand() = default;

} // namespace GameCore::Definition
