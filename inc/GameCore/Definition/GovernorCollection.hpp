#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Governor; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using GovernorCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>;

} // namespace GameCore::Definition
