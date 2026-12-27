#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class BoostName; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using BoostNameCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>;

} // namespace GameCore::Definition
