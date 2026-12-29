#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class NodeDefinition; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> & GetNodeDefinitionDefinitions();

} // namespace GameCore::Definitions
