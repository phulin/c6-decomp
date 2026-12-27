#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitAiType; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using UnitAiTypeCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>;

} // namespace GameCore::Definition
