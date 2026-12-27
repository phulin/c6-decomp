#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Unit_MODE; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using Unit_MODECollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>;

} // namespace GameCore::Definition
