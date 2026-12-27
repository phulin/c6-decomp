#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Government; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & GetGovernmentDefinitions();

} // namespace GameCore::Definitions
