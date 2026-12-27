#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using ImprovementReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>;

} // namespace GameCore::Definition
