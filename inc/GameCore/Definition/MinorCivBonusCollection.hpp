#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class MinorCivBonus; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using MinorCivBonusCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>;

} // namespace GameCore::Definition
