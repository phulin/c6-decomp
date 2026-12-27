#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Agenda; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & GetAgendaDefinitions();

} // namespace GameCore::Definitions
