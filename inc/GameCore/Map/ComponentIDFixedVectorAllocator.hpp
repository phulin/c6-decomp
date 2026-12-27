#pragma once

#include "Libraries.hpp"

namespace GameCore::Map { class ComponentIDFixedVector; }

#include "Platform/StaticHeapAllocator.hpp"
#include "Types/BlockAllocator.hpp"

namespace GameCore::Map {

using ComponentIDFixedVectorAllocator = ::Types::BlockAllocator<GameCore::Map::ComponentIDFixedVector, 4096, ::Platform::StaticHeapAllocator<51, 0>, 8>;

} // namespace GameCore::Map
