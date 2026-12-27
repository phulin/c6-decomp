#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Project; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & GetProjectDefinitions();

} // namespace GameCore::Definitions
