#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class NamedMountain; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using NamedMountainCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>;

} // namespace GameCore::Definition
