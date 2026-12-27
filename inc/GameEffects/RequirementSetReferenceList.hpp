#pragma once

#include "Libraries.hpp"

namespace GameEffects { class IRequirementSet; }

#include "GameEffects/Memory/Allocator.hpp"

namespace GameEffects {

using RequirementSetReferenceList = std::vector<std::shared_ptr<GameEffects::IRequirementSet>, GameEffects::Memory::Allocator<std::shared_ptr<GameEffects::IRequirementSet> > >;

} // namespace GameEffects
