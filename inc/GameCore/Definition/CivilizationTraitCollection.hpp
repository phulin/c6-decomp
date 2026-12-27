#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class CivilizationTrait; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using CivilizationTraitCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>;

} // namespace GameCore::Definition
