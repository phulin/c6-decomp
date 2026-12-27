#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class EmergencyText; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using EmergencyTextCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>;

} // namespace GameCore::Definition
