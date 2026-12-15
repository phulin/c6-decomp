#pragma once

#include "XP2/Types.hpp"

#include <string>

namespace GameCore::AI {

namespace Lists { struct HandlerTest; }
namespace BehaviorTree { class Manager; }

// Implicit copy, move, destruction and copy assignment.
// Linux XP2 RVA 0x2103710 0x2112060 0x26e8bd0 0x26e8c90
class TriggeredTreeInfo {
public:
    // Linux XP2 RVA 0x21036b0
    TriggeredTreeInfo() = default;

private:
    friend struct Lists::HandlerTest;
    friend struct GlobalAi;
    friend class BehaviorTree::Manager;
    std::string TreeName;
    std::string OpName;
    int Priority = 3;
};

} // namespace GameCore::AI
