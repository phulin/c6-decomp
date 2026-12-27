#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class CivicPrereq; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using CivicPrereqReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq>;

} // namespace GameCore::Definition
