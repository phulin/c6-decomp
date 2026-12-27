#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitReplace; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using UnitReplaceCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>;

} // namespace GameCore::Definition
