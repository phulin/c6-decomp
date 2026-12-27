#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resolution; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using ResolutionCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>;

} // namespace GameCore::Definition
