#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resource; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using ResourceCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>;

} // namespace GameCore::Definition
