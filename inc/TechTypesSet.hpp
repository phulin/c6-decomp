#pragma once

#include "Libraries.hpp"
#include "MSVC2012.hpp"

struct TechTypesHash;

#include "GameCore/TechTypes.hpp"

using TechTypesSet = std::MSVC2012::unordered_set<GameCore::TechTypes, TechTypesHash, std::equal_to<GameCore::TechTypes>, std::allocator<GameCore::TechTypes> >;
