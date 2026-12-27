#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class RandomAgendaInEra; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using RandomAgendaInEraCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>;

} // namespace GameCore::Definition
