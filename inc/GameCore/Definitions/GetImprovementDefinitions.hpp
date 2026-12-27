#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & GetImprovementDefinitions();

} // namespace GameCore::Definitions
