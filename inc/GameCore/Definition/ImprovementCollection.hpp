#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using ImprovementCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>;

} // namespace GameCore::Definition
