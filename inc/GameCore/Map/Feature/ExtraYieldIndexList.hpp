#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetYieldDefinitions.hpp"
#include "GameCore/IndexList.hpp"

namespace GameCore::Map::Feature {

using ExtraYieldIndexList = GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>;

} // namespace GameCore::Map::Feature
