#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class EmergencyScoreSource; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using EmergencyScoreSourceCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>;

} // namespace GameCore::Definition
