#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Moment; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using MomentCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>;

} // namespace GameCore::Definition
