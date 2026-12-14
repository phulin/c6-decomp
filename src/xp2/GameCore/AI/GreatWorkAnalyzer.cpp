#include "xp2/GameCore/AI/GreatWorkAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x202b520
GreatWorkAnalyzer::GreatWorkAnalyzer() {
    /* XP2 assembly
    0x202b520: push   rbx
    0x202b521: mov    rbx,rdi
    0x202b524: call   1f4b010 <Platform::Job::Job()@plt>
    0x202b529: mov    rax,QWORD PTR [rip+0x1aef068]        # 3b1a598 <vtable for GameCore::AI::GreatWorkAnalyzer+0x112900>
    0x202b530: add    rax,0x10
    0x202b534: mov    QWORD PTR [rbx],rax
    0x202b537: mov    QWORD PTR [rbx+0x28],0x0
    0x202b53f: mov    BYTE PTR [rbx+0x30],0x0
    0x202b543: pop    rbx
    0x202b544: ret
    */
    xp2::unimplemented(0x202b520);
}

// XP2 pending 0x203bca0
GreatWorkAnalyzer::~GreatWorkAnalyzer() {
    /* XP2 assembly
    0x203bca0: ud2
    */
    xp2::unimplemented(0x203bca0);
}

} // namespace xp2::GameCore::AI
