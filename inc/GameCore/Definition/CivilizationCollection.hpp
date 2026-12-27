#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civilization; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using CivilizationCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>;

} // namespace GameCore::Definition
