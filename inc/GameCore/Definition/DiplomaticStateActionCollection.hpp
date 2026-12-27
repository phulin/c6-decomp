#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticStateAction; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using DiplomaticStateActionCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>;

} // namespace GameCore::Definition
