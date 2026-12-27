#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resource; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & GetResourceDefinitions();

} // namespace GameCore::Definitions
