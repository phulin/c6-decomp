#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class RandomEvent_Feature; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using RandomEvent_FeatureCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>;

} // namespace GameCore::Definition
