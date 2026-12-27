#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class EmergencyAlliance; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using EmergencyAllianceCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>;

} // namespace GameCore::Definition
