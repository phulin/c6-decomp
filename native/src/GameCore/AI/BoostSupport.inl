#pragma once

#include "GameCore/AI/BoostSupport.hpp"
#include "String/BasicT.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x21037b0
inline BoostSupport::BoostSupport()
    : OperationNameHash(0xffffffffu), UniquenessHash(0), TestFunctionHash(0) {}

} // namespace GameCore::AI
