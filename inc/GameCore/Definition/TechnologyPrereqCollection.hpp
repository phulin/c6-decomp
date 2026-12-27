#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class TechnologyPrereq; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using TechnologyPrereqCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>;

} // namespace GameCore::Definition
