#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Type; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using TypeCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>;

} // namespace GameCore::Definition
