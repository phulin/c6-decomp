#include "String/Basic.hpp"
#include "GameCore/AI/Control/Callbacks.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x213d490
const ::String::Basic & Callbacks::GetName() const {
    return s_DefaultName;
}

} // namespace GameCore::AI::Control

namespace GameCore::AI::Control {

const ::String::Basic Callbacks::s_DefaultName("Unknown");

} // namespace GameCore::AI::Control
