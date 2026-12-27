#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class TurnPhase; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using TurnPhaseCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>;

} // namespace GameCore::Definition
