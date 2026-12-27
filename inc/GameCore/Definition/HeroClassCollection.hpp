#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class HeroClass; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using HeroClassCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>;

} // namespace GameCore::Definition
