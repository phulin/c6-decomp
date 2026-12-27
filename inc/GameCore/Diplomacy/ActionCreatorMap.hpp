#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Action { class Instance; }

#include "GameCore/Diplomacy/Action/Types/Type.hpp"

namespace GameCore::Diplomacy {

using ActionCreatorMap = eastl::hash_map<unsigned int, GameCore::Diplomacy::Action::Instance *(*)(GameCore::Diplomacy::Action::Types::Type), eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>;

} // namespace GameCore::Diplomacy
