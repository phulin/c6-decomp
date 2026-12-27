#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & GetUnitDefinitions();

} // namespace GameCore::Definitions
