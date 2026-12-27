#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GovernmentSlot; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using GovernmentSlotCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>;

} // namespace GameCore::Definition
