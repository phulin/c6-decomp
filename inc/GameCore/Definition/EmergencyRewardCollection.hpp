#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class EmergencyReward; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using EmergencyRewardCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward>;

} // namespace GameCore::Definition
