#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class CityEvent; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using CityEventCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>;

} // namespace GameCore::Definition
