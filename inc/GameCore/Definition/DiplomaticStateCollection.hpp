#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticState; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using DiplomaticStateCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>;

} // namespace GameCore::Definition
