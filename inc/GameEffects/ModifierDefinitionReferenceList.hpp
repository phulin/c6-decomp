#pragma once

#include "Libraries.hpp"

namespace GameEffects { class IModifierDefinition; }

#include "GameEffects/Memory/Allocator.hpp"

namespace GameEffects {

using ModifierDefinitionReferenceList = std::vector<std::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::shared_ptr<GameEffects::IModifierDefinition> > >;

} // namespace GameEffects
