#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class PlotEvalCondition; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using PlotEvalConditionCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>;

} // namespace GameCore::Definition
