#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using TechnologyCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>;

} // namespace GameCore::Definition
