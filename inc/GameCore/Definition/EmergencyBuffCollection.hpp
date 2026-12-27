#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class EmergencyBuff; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using EmergencyBuffCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>;

} // namespace GameCore::Definition
