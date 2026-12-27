#pragma once

#include "Libraries.hpp"

namespace GameEffects { class IModifierObject; }

#include "GameEffects/Memory/Allocator.hpp"

namespace GameEffects {

using ModifierObjectReferenceList = std::vector<std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::shared_ptr<GameEffects::IModifierObject> > >;

} // namespace GameEffects
