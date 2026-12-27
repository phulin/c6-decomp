#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticStateAction; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using DiplomaticStateActionReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>;

} // namespace GameCore::Definition
