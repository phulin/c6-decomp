#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Government; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using GovernmentCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>;

} // namespace GameCore::Definition
