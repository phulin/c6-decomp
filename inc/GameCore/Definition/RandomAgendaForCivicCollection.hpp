#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class RandomAgendaForCivic; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using RandomAgendaForCivicCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>;

} // namespace GameCore::Definition
