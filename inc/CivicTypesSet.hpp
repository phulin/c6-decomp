#pragma once

#include "Libraries.hpp"
#include "MSVC2012.hpp"

struct CivicTypesHash;

#include "GameCore/CivicTypes.hpp"

using CivicTypesSet = std::MSVC2012::unordered_set<GameCore::CivicTypes, CivicTypesHash, std::equal_to<GameCore::CivicTypes>, std::allocator<GameCore::CivicTypes> >;
