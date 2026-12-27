#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class CivilizationLevel; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using CivilizationLevelCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>;

} // namespace GameCore::Definition
