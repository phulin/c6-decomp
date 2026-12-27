#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class NamedLake; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using NamedLakeCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>;

} // namespace GameCore::Definition
