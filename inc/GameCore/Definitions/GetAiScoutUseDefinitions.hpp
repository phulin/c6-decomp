#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class AiScoutUse; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> & GetAiScoutUseDefinitions();

} // namespace GameCore::Definitions
