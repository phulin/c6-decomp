#include "xp2/GameEffects/Requirements/PlayerHasSameGovernment.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2385120
const char * PlayerHasSameGovernment::GetTypeName() {
    /* XP2 assembly
    0x2385120: lea    rax,[rip+0xb17871]        # 2e9c998 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7268>
    0x2385127: ret
    */
    xp2::unimplemented(0x2385120);
}

// XP2 pending 0x2385130
void PlayerHasSameGovernment::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2385130: ret
    */
    xp2::unimplemented(0x2385130);
}

// XP2 pending 0x23851f0
// XP2 pending 0x2385250
PlayerHasSameGovernment::~PlayerHasSameGovernment() {
    /* XP2 assembly
    0x23851f0: push   r15
    0x23851f2: push   r14
    0x23851f4: push   rbx
    0x23851f5: mov    rbx,rdi
    0x23851f8: mov    rax,QWORD PTR [rip+0x17863f9]        # 3b0b5f8 <vtable for GameEffects::Requirements::PlayerHasSameGovernment+0xde4f8>
    0x23851ff: add    rax,0x10
    0x2385203: mov    QWORD PTR [rbx],rax
    0x2385206: lea    r14,[rbx+0x88]
    0x238520d: mov    rdi,r14
    0x2385210: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2385215: mov    rdi,r14
    0x2385218: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238521d: mov    rdi,rbx
    0x2385220: pop    rbx
    0x2385221: pop    r14
    0x2385223: pop    r15
    0x2385225: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238522a: mov    r15,rax
    0x238522d: mov    rdi,r14
    0x2385230: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2385235: mov    rdi,rbx
    0x2385238: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238523d: mov    rdi,r15
    0x2385240: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2385250: push   rbx
    0x2385251: mov    rbx,rdi
    0x2385254: call   1eb4a50 <GameEffects::Requirements::PlayerHasSameGovernment::~PlayerHasSameGovernment()@plt>
    0x2385259: mov    rdi,rbx
    0x238525c: pop    rbx
    0x238525d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23851f0);
}

} // namespace xp2::GameEffects::Requirements
