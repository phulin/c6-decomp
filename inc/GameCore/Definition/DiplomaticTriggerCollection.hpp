#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticTrigger; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using DiplomaticTriggerCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>;

} // namespace GameCore::Definition
