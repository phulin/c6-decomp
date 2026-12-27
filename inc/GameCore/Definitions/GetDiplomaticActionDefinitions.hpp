#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticAction; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & GetDiplomaticActionDefinitions();

} // namespace GameCore::Definitions
