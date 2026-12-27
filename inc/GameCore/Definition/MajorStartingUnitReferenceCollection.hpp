#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class MajorStartingUnit; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using MajorStartingUnitReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>;

} // namespace GameCore::Definition
