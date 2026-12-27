#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticStateTransition; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using DiplomaticStateTransitionReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>;

} // namespace GameCore::Definition
