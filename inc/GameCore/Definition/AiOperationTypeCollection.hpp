#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class AiOperationType; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using AiOperationTypeCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>;

} // namespace GameCore::Definition
