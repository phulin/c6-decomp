#include "xp2/GameEffects/Requirements/PlayerHasManyAlliances.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23be100
const char * PlayerHasManyAlliances::GetTypeName() {
    /* XP2 assembly
    0x23be100: lea    rax,[rip+0xae21f1]        # 2ea02f8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xabc8>
    0x23be107: ret
    */
    xp2::unimplemented(0x23be100);
}

// XP2 pending 0x23be110
void PlayerHasManyAlliances::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23be110: ret
    */
    xp2::unimplemented(0x23be110);
}

// XP2 pending 0x23be290
// XP2 pending 0x23be2f0
PlayerHasManyAlliances::~PlayerHasManyAlliances() {
    /* XP2 assembly
    0x23be290: push   r15
    0x23be292: push   r14
    0x23be294: push   rbx
    0x23be295: mov    rbx,rdi
    0x23be298: mov    rax,QWORD PTR [rip+0x174e191]        # 3b0c430 <vtable for GameEffects::Requirements::PlayerHasManyAlliances+0xd8450>
    0x23be29f: add    rax,0x10
    0x23be2a3: mov    QWORD PTR [rbx],rax
    0x23be2a6: lea    r14,[rbx+0x90]
    0x23be2ad: mov    rdi,r14
    0x23be2b0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23be2b5: mov    rdi,r14
    0x23be2b8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be2bd: mov    rdi,rbx
    0x23be2c0: pop    rbx
    0x23be2c1: pop    r14
    0x23be2c3: pop    r15
    0x23be2c5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23be2ca: mov    r15,rax
    0x23be2cd: mov    rdi,r14
    0x23be2d0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be2d5: mov    rdi,rbx
    0x23be2d8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23be2dd: mov    rdi,r15
    0x23be2e0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23be2f0: push   rbx
    0x23be2f1: mov    rbx,rdi
    0x23be2f4: call   1e86530 <GameEffects::Requirements::PlayerHasManyAlliances::~PlayerHasManyAlliances()@plt>
    0x23be2f9: mov    rdi,rbx
    0x23be2fc: pop    rbx
    0x23be2fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23be290);
}

} // namespace xp2::GameEffects::Requirements
