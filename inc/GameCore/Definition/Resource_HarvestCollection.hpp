#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resource_Harvest; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using Resource_HarvestCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>;

} // namespace GameCore::Definition
