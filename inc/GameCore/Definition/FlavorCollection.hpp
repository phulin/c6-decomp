#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Flavor; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using FlavorCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>;

} // namespace GameCore::Definition
