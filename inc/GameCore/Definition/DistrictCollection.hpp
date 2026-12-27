#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class District; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using DistrictCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>;

} // namespace GameCore::Definition
