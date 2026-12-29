#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Unit {

using InstanceArray = ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance *, 8, 1, 51> >;

} // namespace GameCore::Unit

namespace GameCore::Unit { class Instance; }

namespace GameCore::Unit {

using ConstInstanceArray = ::Types::Vector<const GameCore::Unit::Instance *, ::Types::LinearAlloc::DefaultInline<const GameCore::Unit::Instance *, 8, 1, 51> >;

} // namespace GameCore::Unit
