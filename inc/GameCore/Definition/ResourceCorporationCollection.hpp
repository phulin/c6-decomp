#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ResourceCorporation; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using ResourceCorporationCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>;

} // namespace GameCore::Definition
