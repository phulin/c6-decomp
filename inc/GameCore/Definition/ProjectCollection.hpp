#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Project; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using ProjectCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>;

} // namespace GameCore::Definition
