#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GreatPersonIndividual; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using GreatPersonIndividualCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>;

} // namespace GameCore::Definition
