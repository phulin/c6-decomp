#pragma once

#include "Libraries.hpp"

namespace GameEffects { class IModifier; }

#include "GameEffects/Memory/Allocator.hpp"

namespace GameEffects {

using ModifierReferenceList = std::vector<std::shared_ptr<GameEffects::IModifier>, GameEffects::Memory::Allocator<std::shared_ptr<GameEffects::IModifier> > >;

} // namespace GameEffects
