#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Leader; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using LeaderCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>;

} // namespace GameCore::Definition
