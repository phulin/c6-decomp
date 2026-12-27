#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GameSpeed_Scaling; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using GameSpeed_ScalingCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>;

} // namespace GameCore::Definition
