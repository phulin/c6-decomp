#include "xp2/GameEffects/Requirements/CultureBombed.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2378170
const char * CultureBombed::GetTypeName() {
    /* XP2 assembly
    0x2378170: lea    rax,[rip+0xb23c69]        # 2e9bde0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x66b0>
    0x2378177: ret
    */
    xp2::unimplemented(0x2378170);
}

// XP2 pending 0x2378180
void CultureBombed::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2378180: ret
    */
    xp2::unimplemented(0x2378180);
}

// XP2 pending 0x2378240
// XP2 pending 0x23782a0
CultureBombed::~CultureBombed() {
    /* XP2 assembly
    0x2378240: push   r15
    0x2378242: push   r14
    0x2378244: push   rbx
    0x2378245: mov    rbx,rdi
    0x2378248: mov    rax,QWORD PTR [rip+0x179d981]        # 3b15bd0 <vtable for GameEffects::Requirements::CultureBombed+0xeaf60>
    0x237824f: add    rax,0x10
    0x2378253: mov    QWORD PTR [rbx],rax
    0x2378256: lea    r14,[rbx+0x88]
    0x237825d: mov    rdi,r14
    0x2378260: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2378265: mov    rdi,r14
    0x2378268: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237826d: mov    rdi,rbx
    0x2378270: pop    rbx
    0x2378271: pop    r14
    0x2378273: pop    r15
    0x2378275: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237827a: mov    r15,rax
    0x237827d: mov    rdi,r14
    0x2378280: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378285: mov    rdi,rbx
    0x2378288: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237828d: mov    rdi,r15
    0x2378290: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23782a0: push   rbx
    0x23782a1: mov    rbx,rdi
    0x23782a4: call   1f173c0 <GameEffects::Requirements::CultureBombed::~CultureBombed()@plt>
    0x23782a9: mov    rdi,rbx
    0x23782ac: pop    rbx
    0x23782ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2378240);
}

} // namespace xp2::GameEffects::Requirements
