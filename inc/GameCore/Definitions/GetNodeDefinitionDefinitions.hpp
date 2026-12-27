#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class NodeDefinition; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> & GetNodeDefinitionDefinitions();

} // namespace GameCore::Definitions
