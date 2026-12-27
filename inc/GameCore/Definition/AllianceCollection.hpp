#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Alliance; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using AllianceCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>;

} // namespace GameCore::Definition
