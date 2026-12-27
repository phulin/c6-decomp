#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class SettlementPreference; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using SettlementPreferenceCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>;

} // namespace GameCore::Definition
