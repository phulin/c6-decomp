#include "xp2/GameEffects/Requirements/PlayerHasDistrict.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bcd50
const char * PlayerHasDistrict::GetTypeName() {
    /* XP2 assembly
    0x23bcd50: lea    rax,[rip+0xae34e5]        # 2ea023c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xab0c>
    0x23bcd57: ret
    */
    xp2::unimplemented(0x23bcd50);
}

// XP2 pending 0x23bcd60
void PlayerHasDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bcd60: ret
    */
    xp2::unimplemented(0x23bcd60);
}

// XP2 pending 0x23bce80
// XP2 pending 0x23bcee0
PlayerHasDistrict::~PlayerHasDistrict() {
    /* XP2 assembly
    0x23bce80: push   r15
    0x23bce82: push   r14
    0x23bce84: push   rbx
    0x23bce85: mov    rbx,rdi
    0x23bce88: mov    rax,QWORD PTR [rip+0x1760f21]        # 3b1ddb0 <vtable for GameEffects::Requirements::PlayerHasDistrict+0xea2b0>
    0x23bce8f: add    rax,0x10
    0x23bce93: mov    QWORD PTR [rbx],rax
    0x23bce96: lea    r14,[rbx+0x88]
    0x23bce9d: mov    rdi,r14
    0x23bcea0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bcea5: mov    rdi,r14
    0x23bcea8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bcead: mov    rdi,rbx
    0x23bceb0: pop    rbx
    0x23bceb1: pop    r14
    0x23bceb3: pop    r15
    0x23bceb5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bceba: mov    r15,rax
    0x23bcebd: mov    rdi,r14
    0x23bcec0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bcec5: mov    rdi,rbx
    0x23bcec8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bcecd: mov    rdi,r15
    0x23bced0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23bcee0: push   rbx
    0x23bcee1: mov    rbx,rdi
    0x23bcee4: call   1f95650 <GameEffects::Requirements::PlayerHasDistrict::~PlayerHasDistrict()@plt>
    0x23bcee9: mov    rdi,rbx
    0x23bceec: pop    rbx
    0x23bceed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23bce80);
}

} // namespace xp2::GameEffects::Requirements
