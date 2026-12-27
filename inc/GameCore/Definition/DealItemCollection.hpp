#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DealItem; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using DealItemCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>;

} // namespace GameCore::Definition
