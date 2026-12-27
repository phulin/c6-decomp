#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DeforestationEffect; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using DeforestationEffectCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>;

} // namespace GameCore::Definition
