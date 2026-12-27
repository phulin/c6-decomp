#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resource_Consumption; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using Resource_ConsumptionCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>;

} // namespace GameCore::Definition
