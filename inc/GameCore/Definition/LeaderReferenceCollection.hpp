#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Leader; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using LeaderReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>;

} // namespace GameCore::Definition
