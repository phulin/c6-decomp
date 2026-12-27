#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Agenda; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using AgendaReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>;

} // namespace GameCore::Definition
