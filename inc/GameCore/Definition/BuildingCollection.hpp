#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using BuildingCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>;

} // namespace GameCore::Definition
