#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ExclusiveAgenda; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using ExclusiveAgendaCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>;

} // namespace GameCore::Definition
