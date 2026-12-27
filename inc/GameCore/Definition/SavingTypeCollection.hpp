#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class SavingType; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using SavingTypeCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>;

} // namespace GameCore::Definition
