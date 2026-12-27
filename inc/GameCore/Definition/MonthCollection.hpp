#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Month; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using MonthCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>;

} // namespace GameCore::Definition
