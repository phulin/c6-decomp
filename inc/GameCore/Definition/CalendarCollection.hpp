#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Calendar; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using CalendarCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>;

} // namespace GameCore::Definition
