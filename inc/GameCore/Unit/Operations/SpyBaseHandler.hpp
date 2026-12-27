#pragma once

#include "Libraries.hpp"

#include "GameCore/Unit/Operations/BaseHandler.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Unit::Operations {

class SpyBaseHandler : public GameCore::Unit::Operations::BaseHandler {
    using DestinationFixedArray = ::Types::Vector<unsigned int, ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0> >;
public:
    // XP2 declaration 0x2dadb00
    SpyBaseHandler() = default;
};

} // namespace GameCore::Unit::Operations
