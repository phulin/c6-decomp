#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Trait; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using TraitCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>;

} // namespace GameCore::Definition
