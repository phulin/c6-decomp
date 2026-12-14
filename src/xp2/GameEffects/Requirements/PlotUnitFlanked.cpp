#include "xp2/GameEffects/Requirements/PlotUnitFlanked.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2390080
void PlotUnitFlanked::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2390080: ret
    */
    xp2::unimplemented(0x2390080);
}

// XP2 pending 0x2390140
// XP2 pending 0x23901a0
PlotUnitFlanked::~PlotUnitFlanked() {
    /* XP2 assembly
    0x2390140: push   r15
    0x2390142: push   r14
    0x2390144: push   rbx
    0x2390145: mov    rbx,rdi
    0x2390148: mov    rax,QWORD PTR [rip+0x177af11]        # 3b0b060 <vtable for GameEffects::Requirements::PlotUnitFlanked+0xdbcd0>
    0x239014f: add    rax,0x10
    0x2390153: mov    QWORD PTR [rbx],rax
    0x2390156: lea    r14,[rbx+0xa0]
    0x239015d: mov    rdi,r14
    0x2390160: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2390165: mov    rdi,r14
    0x2390168: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239016d: mov    rdi,rbx
    0x2390170: pop    rbx
    0x2390171: pop    r14
    0x2390173: pop    r15
    0x2390175: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x239017a: mov    r15,rax
    0x239017d: mov    rdi,r14
    0x2390180: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2390185: mov    rdi,rbx
    0x2390188: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x239018d: mov    rdi,r15
    0x2390190: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23901a0: push   rbx
    0x23901a1: mov    rbx,rdi
    0x23901a4: call   1ee6800 <GameEffects::Requirements::PlotUnitFlanked::~PlotUnitFlanked()@plt>
    0x23901a9: mov    rdi,rbx
    0x23901ac: pop    rbx
    0x23901ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2390140);
}

} // namespace xp2::GameEffects::Requirements
