#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Kind; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using KindCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind>;

} // namespace GameCore::Definition
