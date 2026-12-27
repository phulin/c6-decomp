#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitReplace; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using UnitReplaceReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>;

} // namespace GameCore::Definition
