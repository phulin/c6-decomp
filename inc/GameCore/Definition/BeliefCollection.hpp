#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Belief; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using BeliefCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>;

} // namespace GameCore::Definition
