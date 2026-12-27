#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Era; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using EraCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>;

} // namespace GameCore::Definition
