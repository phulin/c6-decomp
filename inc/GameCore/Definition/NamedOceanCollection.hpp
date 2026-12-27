#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class NamedOcean; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using NamedOceanCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>;

} // namespace GameCore::Definition
