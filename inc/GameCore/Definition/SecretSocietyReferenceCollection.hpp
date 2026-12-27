#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class SecretSociety; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using SecretSocietyReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>;

} // namespace GameCore::Definition
