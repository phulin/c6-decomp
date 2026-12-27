#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & GetYieldDefinitions();

} // namespace GameCore::Definitions
