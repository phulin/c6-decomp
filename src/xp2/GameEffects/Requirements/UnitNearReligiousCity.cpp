#include "xp2/GameEffects/Requirements/UnitNearReligiousCity.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2397a30
void UnitNearReligiousCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2397a30: ret
    */
    xp2::unimplemented(0x2397a30);
}

// XP2 pending 0x2397c90
// XP2 pending 0x2397d40
UnitNearReligiousCity::~UnitNearReligiousCity() {
    /* XP2 assembly
    0x2397c90: push   r15
    0x2397c92: push   r14
    0x2397c94: push   r12
    0x2397c96: push   rbx
    0x2397c97: push   rax
    0x2397c98: mov    r12,rdi
    0x2397c9b: mov    rax,QWORD PTR [rip+0x17747ee]        # 3b0c490 <vtable for GameEffects::Requirements::UnitNearReligiousCity+0xdc0a0>
    0x2397ca2: add    rax,0x10
    0x2397ca6: mov    QWORD PTR [r12],rax
    0x2397caa: lea    r14,[r12+0x90]
    0x2397cb2: mov    rdi,r14
    0x2397cb5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2397cba: lea    r15,[r12+0xa0]
    0x2397cc2: mov    rdi,r15
    0x2397cc5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2397cca: lea    rbx,[r12+0xb0]
    0x2397cd2: mov    rdi,rbx
    0x2397cd5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2397cda: mov    rdi,rbx
    0x2397cdd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397ce2: mov    rdi,r15
    0x2397ce5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397cea: mov    rdi,r14
    0x2397ced: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397cf2: mov    rdi,r12
    0x2397cf5: add    rsp,0x8
    0x2397cf9: pop    rbx
    0x2397cfa: pop    r12
    0x2397cfc: pop    r14
    0x2397cfe: pop    r15
    0x2397d00: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2397d05: mov    rbx,rax
    0x2397d08: lea    rdi,[r12+0xb0]
    0x2397d10: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397d15: lea    rdi,[r12+0xa0]
    0x2397d1d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397d22: mov    rdi,r14
    0x2397d25: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397d2a: mov    rdi,r12
    0x2397d2d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2397d32: mov    rdi,rbx
    0x2397d35: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2397d40: push   rbx
    0x2397d41: mov    rbx,rdi
    0x2397d44: call   1f2e390 <GameEffects::Requirements::UnitNearReligiousCity::~UnitNearReligiousCity()@plt>
    0x2397d49: mov    rdi,rbx
    0x2397d4c: pop    rbx
    0x2397d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2397c90);
}

} // namespace xp2::GameEffects::Requirements
