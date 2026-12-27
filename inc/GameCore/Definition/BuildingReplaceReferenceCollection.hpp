#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class BuildingReplace; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using BuildingReplaceReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>;

} // namespace GameCore::Definition
