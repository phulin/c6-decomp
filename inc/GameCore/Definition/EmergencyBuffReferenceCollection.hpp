#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class EmergencyBuff; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using EmergencyBuffReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>;

} // namespace GameCore::Definition
