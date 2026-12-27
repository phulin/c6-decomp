#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class NamedVolcano; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using NamedVolcanoCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>;

} // namespace GameCore::Definition
