#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class MinorCivBonus; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> & GetMinorCivBonusDefinitions();

} // namespace GameCore::Definitions
