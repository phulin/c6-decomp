#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Unit::Operations {

class SpyBaseHandler : public GameCore::Unit::Operations::BaseHandler {
    using DestinationFixedArray = ::Types::Vector<unsigned int, ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0> >;
public:
    // XP2 declaration 0x2dadb00
    SpyBaseHandler();
};

} // namespace GameCore::Unit::Operations
