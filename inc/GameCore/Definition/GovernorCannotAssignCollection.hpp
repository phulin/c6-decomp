#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GovernorCannotAssign; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using GovernorCannotAssignCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>;

} // namespace GameCore::Definition
