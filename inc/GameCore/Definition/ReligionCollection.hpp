#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Religion; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using ReligionCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>;

} // namespace GameCore::Definition
