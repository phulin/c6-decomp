#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Project_MODE; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using Project_MODECollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>;

} // namespace GameCore::Definition
