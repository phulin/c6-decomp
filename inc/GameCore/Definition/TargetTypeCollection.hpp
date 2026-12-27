#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class TargetType; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using TargetTypeCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>;

} // namespace GameCore::Definition
