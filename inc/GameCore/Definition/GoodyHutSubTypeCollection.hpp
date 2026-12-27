#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GoodyHutSubType; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using GoodyHutSubTypeCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>;

} // namespace GameCore::Definition
