#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Trait; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using TraitReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>;

} // namespace GameCore::Definition
