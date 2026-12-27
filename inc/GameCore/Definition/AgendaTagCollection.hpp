#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class AgendaTag; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using AgendaTagCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>;

} // namespace GameCore::Definition
