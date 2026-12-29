#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Action { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

namespace GameCore::Diplomacy {

using ActionCreatorMap = eastl::hash_map<unsigned int, GameCore::Diplomacy::Action::Instance *(*)(GameCore::Diplomacy::Action::Types::Type), eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>;

} // namespace GameCore::Diplomacy
