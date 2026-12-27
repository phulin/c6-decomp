#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using YieldCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>;

} // namespace GameCore::Definition
