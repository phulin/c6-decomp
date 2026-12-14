#include "xp2/GameEffects/Requirements/PlayerHasBuilding.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bc590
const char * PlayerHasBuilding::GetTypeName() {
    /* XP2 assembly
    0x23bc590: lea    rax,[rip+0xae3c2d]        # 2ea01c4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaa94>
    0x23bc597: ret
    */
    xp2::unimplemented(0x23bc590);
}

// XP2 pending 0x23bc5a0
void PlayerHasBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bc5a0: ret
    */
    xp2::unimplemented(0x23bc5a0);
}

// XP2 pending 0x23bc6c0
// XP2 pending 0x23bc720
PlayerHasBuilding::~PlayerHasBuilding() {
    /* XP2 assembly
    0x23bc6c0: push   r15
    0x23bc6c2: push   r14
    0x23bc6c4: push   rbx
    0x23bc6c5: mov    rbx,rdi
    0x23bc6c8: mov    rax,QWORD PTR [rip+0x17579b9]        # 3b14088 <vtable for GameEffects::Requirements::PlayerHasBuilding+0xe07f8>
    0x23bc6cf: add    rax,0x10
    0x23bc6d3: mov    QWORD PTR [rbx],rax
    0x23bc6d6: lea    r14,[rbx+0x88]
    0x23bc6dd: mov    rdi,r14
    0x23bc6e0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bc6e5: mov    rdi,r14
    0x23bc6e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc6ed: mov    rdi,rbx
    0x23bc6f0: pop    rbx
    0x23bc6f1: pop    r14
    0x23bc6f3: pop    r15
    0x23bc6f5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bc6fa: mov    r15,rax
    0x23bc6fd: mov    rdi,r14
    0x23bc700: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc705: mov    rdi,rbx
    0x23bc708: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bc70d: mov    rdi,r15
    0x23bc710: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23bc720: push   rbx
    0x23bc721: mov    rbx,rdi
    0x23bc724: call   1ed7820 <GameEffects::Requirements::PlayerHasBuilding::~PlayerHasBuilding()@plt>
    0x23bc729: mov    rdi,rbx
    0x23bc72c: pop    rbx
    0x23bc72d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23bc6c0);
}

} // namespace xp2::GameEffects::Requirements
