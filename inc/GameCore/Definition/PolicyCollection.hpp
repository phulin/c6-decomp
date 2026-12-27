#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Policy; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using PolicyCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>;

} // namespace GameCore::Definition
