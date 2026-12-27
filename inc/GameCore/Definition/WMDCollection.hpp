#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class WMD; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using WMDCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>;

} // namespace GameCore::Definition
