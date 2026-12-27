#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using BuildingReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>;

} // namespace GameCore::Definition
