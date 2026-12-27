#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticAction; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using DiplomaticActionReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>;

} // namespace GameCore::Definition
