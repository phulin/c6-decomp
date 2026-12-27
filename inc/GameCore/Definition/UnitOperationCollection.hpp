#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitOperation; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using UnitOperationCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>;

} // namespace GameCore::Definition
