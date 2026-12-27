#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DistrictReplace; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using DistrictReplaceCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>;

} // namespace GameCore::Definition
