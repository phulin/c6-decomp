#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resource_Harvest; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using Resource_HarvestReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>;

} // namespace GameCore::Definition
