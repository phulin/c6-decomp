#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x21037b0
inline BoostSupport::BoostSupport()
    : OperationNameHash(0xffffffffu), UniquenessHash(0), TestFunctionHash(0) {}

} // namespace GameCore::AI
