#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class PseudoYield; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> & GetPseudoYieldDefinitions();

} // namespace GameCore::Definitions
