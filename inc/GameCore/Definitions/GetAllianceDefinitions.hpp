#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Alliance; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> & GetAllianceDefinitions();

} // namespace GameCore::Definitions
