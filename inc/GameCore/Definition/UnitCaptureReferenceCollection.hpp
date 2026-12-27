#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitCapture; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using UnitCaptureReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>;

} // namespace GameCore::Definition
