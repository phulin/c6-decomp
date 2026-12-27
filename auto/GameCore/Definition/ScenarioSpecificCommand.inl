#pragma once
#include "GameCore/Definition/ScenarioSpecificCommand.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::ScenarioSpecificCommand::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::ScenarioSpecificCommand::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void ScenarioSpecificCommand::SetCommandName(const char * commandName) {
    if (commandName) {
        m_CommandName = commandName;
    } else {
        m_CommandName.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ScenarioSpecificCommand::SetTraitName(const char * traitName) {
    if (traitName) {
        m_TraitName = traitName;
    } else {
        m_TraitName.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ScenarioSpecificCommand::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline ScenarioSpecificCommand::~ScenarioSpecificCommand() = default;
}
