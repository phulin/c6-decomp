#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class CommemorationType; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using CommemorationTypeCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>;

} // namespace GameCore::Definition
