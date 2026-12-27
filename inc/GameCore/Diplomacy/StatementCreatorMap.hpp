#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Statement { class Instance; }

#include "GameCore/Diplomacy/Statement/Types/Type.hpp"

namespace GameCore::Diplomacy {

using StatementCreatorMap = eastl::hash_map<unsigned int, GameCore::Diplomacy::Statement::Instance *(*)(GameCore::Diplomacy::Statement::Types::Type), eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>;

} // namespace GameCore::Diplomacy
