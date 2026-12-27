#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticState; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using DiplomaticStateReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>;

} // namespace GameCore::Definition
