#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Feature_Floodplain; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using Feature_FloodplainCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>;

} // namespace GameCore::Definition
