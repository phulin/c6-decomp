#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ExcludedGreatPersonClass; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using ExcludedGreatPersonClassReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass>;

} // namespace GameCore::Definition
