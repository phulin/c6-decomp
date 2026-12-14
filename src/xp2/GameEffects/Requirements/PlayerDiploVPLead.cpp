#include "xp2/GameEffects/Requirements/PlayerDiploVPLead.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f2760
const char * PlayerDiploVPLead::GetTypeName() {
    /* XP2 assembly
    0x23f2760: lea    rax,[rip+0xab2cb7]        # 2ea541e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfcee>
    0x23f2767: ret
    */
    xp2::unimplemented(0x23f2760);
}

// XP2 pending 0x23f2770
void PlayerDiploVPLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2770: ret
    */
    xp2::unimplemented(0x23f2770);
}

// XP2 pending 0x23f2910
// XP2 pending 0x23f2970
PlayerDiploVPLead::~PlayerDiploVPLead() {
    /* XP2 assembly
    0x23f2910: push   r15
    0x23f2912: push   r14
    0x23f2914: push   rbx
    0x23f2915: mov    rbx,rdi
    0x23f2918: mov    rax,QWORD PTR [rip+0x172e151]        # 3b20a70 <vtable for GameEffects::Requirements::PlayerDiploVPLead+0xe8c10>
    0x23f291f: add    rax,0x10
    0x23f2923: mov    QWORD PTR [rbx],rax
    0x23f2926: lea    r14,[rbx+0x90]
    0x23f292d: mov    rdi,r14
    0x23f2930: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f2935: mov    rdi,r14
    0x23f2938: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f293d: mov    rdi,rbx
    0x23f2940: pop    rbx
    0x23f2941: pop    r14
    0x23f2943: pop    r15
    0x23f2945: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f294a: mov    r15,rax
    0x23f294d: mov    rdi,r14
    0x23f2950: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f2955: mov    rdi,rbx
    0x23f2958: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f295d: mov    rdi,r15
    0x23f2960: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23f2970: push   rbx
    0x23f2971: mov    rbx,rdi
    0x23f2974: call   1f85170 <GameEffects::Requirements::PlayerDiploVPLead::~PlayerDiploVPLead()@plt>
    0x23f2979: mov    rdi,rbx
    0x23f297c: pop    rbx
    0x23f297d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23f2910);
}

} // namespace xp2::GameEffects::Requirements
