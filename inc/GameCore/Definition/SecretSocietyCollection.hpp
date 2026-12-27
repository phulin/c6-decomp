#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class SecretSociety; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using SecretSocietyCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>;

} // namespace GameCore::Definition
