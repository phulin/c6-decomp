#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class BuildingPrereq; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using BuildingPrereqCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>;

} // namespace GameCore::Definition
