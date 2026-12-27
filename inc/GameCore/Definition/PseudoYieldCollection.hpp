#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class PseudoYield; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using PseudoYieldCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>;

} // namespace GameCore::Definition
