#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class StartingCivic; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using StartingCivicReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>;

} // namespace GameCore::Definition
