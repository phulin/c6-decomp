#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Agenda; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using AgendaCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>;

} // namespace GameCore::Definition
