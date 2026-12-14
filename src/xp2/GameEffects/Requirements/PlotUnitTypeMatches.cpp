#include "xp2/GameEffects/Requirements/PlotUnitTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2390460
void PlotUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2390460: ret
    */
    xp2::unimplemented(0x2390460);
}

// XP2 pending 0x2390600
// XP2 pending 0x2390660
PlotUnitTypeMatches::~PlotUnitTypeMatches() {
    /* XP2 assembly
    0x2390600: push   r15
    0x2390602: push   r14
    0x2390604: push   rbx
    0x2390605: mov    rbx,rdi
    0x2390608: mov    rax,QWORD PTR [rip+0x1776ba9]        # 3b071b8 <vtable for GameEffects::Requirements::PlotUnitTypeMatches+0xd7d48>
    0x239060f: add    rax,0x10
    0x2390613: mov    QWORD PTR [rbx],rax
    0x2390616: lea    r14,[rbx+0x90]
    0x239061d: mov    rdi,r14
    0x2390620: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2390625: mov    rdi,r14
    0x2390628: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239062d: mov    rdi,rbx
    0x2390630: pop    rbx
    0x2390631: pop    r14
    0x2390633: pop    r15
    0x2390635: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239063a: mov    r15,rax
    0x239063d: mov    rdi,r14
    0x2390640: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2390645: mov    rdi,rbx
    0x2390648: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239064d: mov    rdi,r15
    0x2390650: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2390660: push   rbx
    0x2390661: mov    rbx,rdi
    0x2390664: call   1f4d1b0 <GameEffects::Requirements::PlotUnitTypeMatches::~PlotUnitTypeMatches()@plt>
    0x2390669: mov    rdi,rbx
    0x239066c: pop    rbx
    0x239066d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2390600);
}

} // namespace xp2::GameEffects::Requirements
