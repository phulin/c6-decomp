#include "GameCore/AI/Control/Callbacks.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x213c5d0
Callbacks::Callbacks() = default;

// Linux XP2 RVA 0x213d490
const std::string& Callbacks::GetName() const {
    return s_DefaultName;
}

} // namespace GameCore::AI::Control
