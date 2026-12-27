#pragma once

#include "Libraries.hpp"

namespace GameEffects { class IRequirement; }

#include "GameEffects/Memory/Allocator.hpp"

namespace GameEffects {

using RequirementReferenceList = std::vector<std::shared_ptr<GameEffects::IRequirement>, GameEffects::Memory::Allocator<std::shared_ptr<GameEffects::IRequirement> > >;

} // namespace GameEffects
