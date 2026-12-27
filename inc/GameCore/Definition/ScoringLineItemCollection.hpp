#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ScoringLineItem; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using ScoringLineItemCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>;

} // namespace GameCore::Definition
