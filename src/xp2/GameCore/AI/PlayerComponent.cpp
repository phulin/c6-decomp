#include "xp2/GameCore/AI/PlayerComponent.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2824740
PlayerComponent::PlayerComponent() {
    /* XP2 assembly
    0x2824740: mov    rax,QWORD PTR [rip+0x12f66a9]        # 3b1adf0 <vtable for GameCore::AI::PlayerComponent+0x60518>
    0x2824747: add    rax,0x10
    0x282474b: mov    QWORD PTR [rdi],rax
    0x282474e: ret
    */
    xp2::unimplemented(0x2824740);
}

// XP2 pending 0x2824750
// XP2 pending 0x2824760
PlayerComponent::~PlayerComponent() {
    /* XP2 assembly
    0x2824750: ret
    */
    /* XP2 assembly
    0x2824760: ud2
    */
    xp2::unimplemented(0x2824750);
}

} // namespace xp2::GameCore::AI
