#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Religion; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using ReligionReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>;

} // namespace GameCore::Definition
