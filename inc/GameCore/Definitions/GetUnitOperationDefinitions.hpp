#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitOperation; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> & GetUnitOperationDefinitions();

} // namespace GameCore::Definitions
