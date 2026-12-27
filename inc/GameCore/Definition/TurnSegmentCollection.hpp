#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class TurnSegment; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using TurnSegmentCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>;

} // namespace GameCore::Definition
