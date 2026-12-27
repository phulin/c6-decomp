#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using UnitCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>;

} // namespace GameCore::Definition
