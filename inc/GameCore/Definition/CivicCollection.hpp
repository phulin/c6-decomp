#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using CivicCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>;

} // namespace GameCore::Definition
