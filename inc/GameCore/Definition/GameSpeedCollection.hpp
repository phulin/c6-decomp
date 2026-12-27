#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GameSpeed; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using GameSpeedCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>;

} // namespace GameCore::Definition
