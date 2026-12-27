#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class HeroClassUnitCommand; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using HeroClassUnitCommandCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>;

} // namespace GameCore::Definition
