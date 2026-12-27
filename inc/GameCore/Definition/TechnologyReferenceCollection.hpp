#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using TechnologyReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>;

} // namespace GameCore::Definition
