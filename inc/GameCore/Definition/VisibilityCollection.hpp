#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Visibility; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using VisibilityCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>;

} // namespace GameCore::Definition
