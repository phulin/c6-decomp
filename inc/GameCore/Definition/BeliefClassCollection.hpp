#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class BeliefClass; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using BeliefClassCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>;

} // namespace GameCore::Definition
