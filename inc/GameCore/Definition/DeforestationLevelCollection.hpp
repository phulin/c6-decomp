#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DeforestationLevel; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using DeforestationLevelCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>;

} // namespace GameCore::Definition
