#include "xp2/GameEffects/Requirements/PlayerHasCompletedProject.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2380ec0
const char * PlayerHasCompletedProject::GetTypeName() {
    /* XP2 assembly
    0x2380ec0: lea    rax,[rip+0xb1b7e6]        # 2e9c6ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6f7d>
    0x2380ec7: ret
    */
    xp2::unimplemented(0x2380ec0);
}

// XP2 pending 0x2380ed0
void PlayerHasCompletedProject::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2380ed0: ret
    */
    xp2::unimplemented(0x2380ed0);
}

// XP2 pending 0x2381090
// XP2 pending 0x23810f0
PlayerHasCompletedProject::~PlayerHasCompletedProject() {
    /* XP2 assembly
    0x2381090: push   r15
    0x2381092: push   r14
    0x2381094: push   rbx
    0x2381095: mov    rbx,rdi
    0x2381098: mov    rax,QWORD PTR [rip+0x179f2a9]        # 3b20348 <vtable for GameEffects::Requirements::PlayerHasCompletedProject+0xf3c08>
    0x238109f: add    rax,0x10
    0x23810a3: mov    QWORD PTR [rbx],rax
    0x23810a6: lea    r14,[rbx+0x88]
    0x23810ad: mov    rdi,r14
    0x23810b0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23810b5: mov    rdi,r14
    0x23810b8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23810bd: mov    rdi,rbx
    0x23810c0: pop    rbx
    0x23810c1: pop    r14
    0x23810c3: pop    r15
    0x23810c5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23810ca: mov    r15,rax
    0x23810cd: mov    rdi,r14
    0x23810d0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23810d5: mov    rdi,rbx
    0x23810d8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23810dd: mov    rdi,r15
    0x23810e0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23810f0: push   rbx
    0x23810f1: mov    rbx,rdi
    0x23810f4: call   1e000c0 <GameEffects::Requirements::PlayerHasCompletedProject::~PlayerHasCompletedProject()@plt>
    0x23810f9: mov    rdi,rbx
    0x23810fc: pop    rbx
    0x23810fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2381090);
}

} // namespace xp2::GameEffects::Requirements
