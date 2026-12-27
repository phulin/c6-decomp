#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ScoringCategory; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using ScoringCategoryCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>;

} // namespace GameCore::Definition
