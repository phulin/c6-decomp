#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class NodeDefinition; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using NodeDefinitionCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>;

} // namespace GameCore::Definition
