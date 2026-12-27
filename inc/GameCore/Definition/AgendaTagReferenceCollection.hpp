#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class AgendaTag; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using AgendaTagReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>;

} // namespace GameCore::Definition
