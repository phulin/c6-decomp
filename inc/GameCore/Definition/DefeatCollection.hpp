#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Defeat; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using DefeatCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>;

} // namespace GameCore::Definition
