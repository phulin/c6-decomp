#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GovernmentBonusName; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using GovernmentBonusNameCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>;

} // namespace GameCore::Definition
