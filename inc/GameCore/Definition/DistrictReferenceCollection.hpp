#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class District; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using DistrictReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>;

} // namespace GameCore::Definition
