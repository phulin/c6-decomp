#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Continent; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using ContinentCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>;

} // namespace GameCore::Definition
