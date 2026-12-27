#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class EmergencyScoreSource; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using EmergencyScoreSourceReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>;

} // namespace GameCore::Definition
