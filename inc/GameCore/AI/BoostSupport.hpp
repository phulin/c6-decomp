#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BoostFunction.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "uint32.hpp"

namespace GameCore::AI {

struct BoostSupport {
    ::String::Basic BehaviorTreeName;
    uint32 OperationNameHash;
    uint32 UniquenessHash;
    uint32 TestFunctionHash;
    GameCore::AI::BoostFunction BoostTestFunction;
    // XP2 declaration 0x21037b0
    BoostSupport();
    void Reset();
};

} // namespace GameCore::AI
