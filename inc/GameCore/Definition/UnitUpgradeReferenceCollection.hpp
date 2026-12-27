#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitUpgrade; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using UnitUpgradeReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>;

} // namespace GameCore::Definition
