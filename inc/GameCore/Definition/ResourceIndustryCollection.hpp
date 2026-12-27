#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ResourceIndustry; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using ResourceIndustryCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>;

} // namespace GameCore::Definition
