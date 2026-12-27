#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class RealismSetting; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using RealismSettingCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>;

} // namespace GameCore::Definition
