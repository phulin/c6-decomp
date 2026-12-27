#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Difficulty; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using DifficultyCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>;

} // namespace GameCore::Definition
