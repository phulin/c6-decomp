#pragma once

#include "Reconstruction/inc/Libraries.hpp"
#include "Reconstruction/inc/MSVC2012.hpp"

struct CivicTypesHash;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

using CivicTypesSet = std::MSVC2012::unordered_set<GameCore::CivicTypes, CivicTypesHash, std::equal_to<GameCore::CivicTypes>, std::allocator<GameCore::CivicTypes> >;
