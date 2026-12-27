#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Project; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using ProjectReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>;

} // namespace GameCore::Definition
