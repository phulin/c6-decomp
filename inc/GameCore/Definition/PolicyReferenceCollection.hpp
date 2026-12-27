#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Policy; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using PolicyReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>;

} // namespace GameCore::Definition
