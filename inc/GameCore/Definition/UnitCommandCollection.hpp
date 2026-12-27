#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitCommand; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using UnitCommandCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>;

} // namespace GameCore::Definition
