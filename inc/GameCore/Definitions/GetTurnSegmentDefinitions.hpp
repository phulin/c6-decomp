#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class TurnSegment; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> & GetTurnSegmentDefinitions();

} // namespace GameCore::Definitions
