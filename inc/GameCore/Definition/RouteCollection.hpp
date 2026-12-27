#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Route; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using RouteCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>;

} // namespace GameCore::Definition
