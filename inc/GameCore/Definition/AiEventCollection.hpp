#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class AiEvent; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using AiEventCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>;

} // namespace GameCore::Definition
