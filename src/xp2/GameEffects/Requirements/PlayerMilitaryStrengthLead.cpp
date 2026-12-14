#include "xp2/GameEffects/Requirements/PlayerMilitaryStrengthLead.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2387ed0
const char * PlayerMilitaryStrengthLead::GetTypeName() {
    /* XP2 assembly
    0x2387ed0: lea    rax,[rip+0xb14d50]        # 2e9cc27 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x74f7>
    0x2387ed7: ret
    */
    xp2::unimplemented(0x2387ed0);
}

// XP2 pending 0x2387ee0
void PlayerMilitaryStrengthLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2387ee0: ret
    */
    xp2::unimplemented(0x2387ee0);
}

// XP2 pending 0x23880e0
// XP2 pending 0x2388140
PlayerMilitaryStrengthLead::~PlayerMilitaryStrengthLead() {
    /* XP2 assembly
    0x23880e0: push   r15
    0x23880e2: push   r14
    0x23880e4: push   rbx
    0x23880e5: mov    rbx,rdi
    0x23880e8: mov    rax,QWORD PTR [rip+0x1782219]        # 3b0a308 <vtable for GameEffects::Requirements::PlayerMilitaryStrengthLead+0xdc918>
    0x23880ef: add    rax,0x10
    0x23880f3: mov    QWORD PTR [rbx],rax
    0x23880f6: lea    r14,[rbx+0x98]
    0x23880fd: mov    rdi,r14
    0x2388100: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2388105: mov    rdi,r14
    0x2388108: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238810d: mov    rdi,rbx
    0x2388110: pop    rbx
    0x2388111: pop    r14
    0x2388113: pop    r15
    0x2388115: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238811a: mov    r15,rax
    0x238811d: mov    rdi,r14
    0x2388120: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2388125: mov    rdi,rbx
    0x2388128: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238812d: mov    rdi,r15
    0x2388130: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2388140: push   rbx
    0x2388141: mov    rbx,rdi
    0x2388144: call   1f26fa0 <GameEffects::Requirements::PlayerMilitaryStrengthLead::~PlayerMilitaryStrengthLead()@plt>
    0x2388149: mov    rdi,rbx
    0x238814c: pop    rbx
    0x238814d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23880e0);
}

} // namespace xp2::GameEffects::Requirements
