#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & GetBuildingDefinitions();

} // namespace GameCore::Definitions
