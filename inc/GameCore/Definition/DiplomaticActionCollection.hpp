#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticAction; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using DiplomaticActionCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>;

} // namespace GameCore::Definition
