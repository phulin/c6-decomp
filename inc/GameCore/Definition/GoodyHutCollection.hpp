#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GoodyHut; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using GoodyHutCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>;

} // namespace GameCore::Definition
