#pragma once

#include "Reconstruction/inc/Libraries.hpp"
#include "Reconstruction/inc/MSVC2012.hpp"

struct TechTypesHash;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

using TechTypesSet = std::MSVC2012::unordered_set<GameCore::TechTypes, TechTypesHash, std::equal_to<GameCore::TechTypes>, std::allocator<GameCore::TechTypes> >;
