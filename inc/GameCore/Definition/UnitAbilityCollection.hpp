#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitAbility; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using UnitAbilityCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>;

} // namespace GameCore::Definition
