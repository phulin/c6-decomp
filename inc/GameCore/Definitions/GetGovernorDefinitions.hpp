#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Governor; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> & GetGovernorDefinitions();

} // namespace GameCore::Definitions
