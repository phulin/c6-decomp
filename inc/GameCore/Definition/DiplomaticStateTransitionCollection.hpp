#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticStateTransition; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using DiplomaticStateTransitionCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>;

} // namespace GameCore::Definition
