#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class TechnologyPrereq; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using TechnologyPrereqReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>;

} // namespace GameCore::Definition
