#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Strategy; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using StrategyCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>;

} // namespace GameCore::Definition
