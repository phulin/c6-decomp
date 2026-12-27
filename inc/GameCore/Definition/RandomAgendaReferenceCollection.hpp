#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class RandomAgenda; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using RandomAgendaReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>;

} // namespace GameCore::Definition
