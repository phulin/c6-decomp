#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticVisibilitySource; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using DiplomaticVisibilitySourceCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>;

} // namespace GameCore::Definition
