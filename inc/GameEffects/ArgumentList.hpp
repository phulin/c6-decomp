#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct ArgumentDefinition; }

#include "GameEffects/Memory/Allocator.hpp"

namespace GameEffects {

using ArgumentList = std::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >;

} // namespace GameEffects
