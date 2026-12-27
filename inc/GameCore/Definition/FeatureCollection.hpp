#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Feature; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using FeatureCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>;

} // namespace GameCore::Definition
