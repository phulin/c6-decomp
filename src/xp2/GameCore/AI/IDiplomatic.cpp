#include "xp2/GameCore/AI/IDiplomatic.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x206c530
IDiplomatic::IDiplomatic() {
    /* XP2 assembly
    0x206c530: mov    rax,QWORD PTR [rip+0x1aa54f9]        # 3b11a30 <vtable for GameCore::AI::IDiplomatic+0x108918>
    0x206c537: add    rax,0x10
    0x206c53b: mov    QWORD PTR [rdi],rax
    0x206c53e: ret
    */
    xp2::unimplemented(0x206c530);
}

// XP2 pending 0x206fa90
// XP2 pending 0x206faa0
IDiplomatic::~IDiplomatic() {
    /* XP2 assembly
    0x206fa90: ret
    */
    /* XP2 assembly
    0x206faa0: ud2
    */
    xp2::unimplemented(0x206fa90);
}

} // namespace xp2::GameCore::AI
