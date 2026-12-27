#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class CivicPrereq; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using CivicPrereqCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>;

} // namespace GameCore::Definition
