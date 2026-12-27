#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resolution; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> & GetResolutionDefinitions();

} // namespace GameCore::Definitions
