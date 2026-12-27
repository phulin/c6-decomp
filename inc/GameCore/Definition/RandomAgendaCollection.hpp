#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class RandomAgenda; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using RandomAgendaCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>;

} // namespace GameCore::Definition
