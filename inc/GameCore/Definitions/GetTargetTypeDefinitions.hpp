#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class TargetType; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> & GetTargetTypeDefinitions();

} // namespace GameCore::Definitions
