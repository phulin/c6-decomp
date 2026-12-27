#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class MomentDataType; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using MomentDataTypeCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>;

} // namespace GameCore::Definition
