#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ProjectPrereq; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using ProjectPrereqReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>;

} // namespace GameCore::Definition
