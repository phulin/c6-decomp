#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class MapTemperature; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using MapTemperatureCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>;

} // namespace GameCore::Definition
