#include "xp2/GameCore/Diplomacy/Action/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Action {

// XP2 pending 0x290e1b0
// XP2 pending 0x290e1c0
Instance::~Instance() {
    /* XP2 assembly
    0x290e1b0: ret
    */
    /* XP2 assembly
    0x290e1c0: ud2
    */
    xp2::unimplemented(0x290e1b0);
}

} // namespace xp2::GameCore::Diplomacy::Action
