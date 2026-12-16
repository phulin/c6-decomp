#pragma once

#include "XP2/Types.hpp"

#include <functional>
#include <string>

namespace GameCore::AI {

namespace Lists { struct HandlerTest; }

// Implicit copy, move, destruction and copy assignment.
// Linux XP2 RVA 0x1fce3d0 0x1fce4a0 0x1fce580 0x21135b0
class BoostSupport {
public:
    // Linux XP2 RVA 0x21037b0
    BoostSupport() = default;

private:
    friend struct Lists::HandlerTest;
    friend struct ImprovementTimingTest;
    friend struct GlobalAi;
    friend class BoostManager;
    friend class BoostSupportFunctions;
    std::string BehaviorTreeName;
    uint32_t OperationNameHash = UINT32_MAX;
    uint32_t UniquenessHash = 0;
    uint32_t TestFunctionHash = 0;
    std::function<bool(const Definition::Boost&, const Player::Instance&)> BoostTestFunction;
};

} // namespace GameCore::AI
