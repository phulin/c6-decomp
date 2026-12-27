#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class EmergencyGoalText; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using EmergencyGoalTextCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>;

} // namespace GameCore::Definition
