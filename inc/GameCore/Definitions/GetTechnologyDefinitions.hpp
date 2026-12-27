#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & GetTechnologyDefinitions();

} // namespace GameCore::Definitions
