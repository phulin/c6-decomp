#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using UnitReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>;

} // namespace GameCore::Definition
