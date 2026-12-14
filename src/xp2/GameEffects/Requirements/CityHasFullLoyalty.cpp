#include "xp2/GameEffects/Requirements/CityHasFullLoyalty.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b0950
const char * CityHasFullLoyalty::GetTypeName() {
    /* XP2 assembly
    0x23b0950: lea    rax,[rip+0xaeeeb1]        # 2e9f808 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa0d8>
    0x23b0957: ret
    */
    xp2::unimplemented(0x23b0950);
}

// XP2 pending 0x23b0960
void CityHasFullLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b0960: ret
    */
    xp2::unimplemented(0x23b0960);
}

// XP2 pending 0x23b0b40
// XP2 pending 0x23b0ba0
CityHasFullLoyalty::~CityHasFullLoyalty() {
    /* XP2 assembly
    0x23b0b40: push   r15
    0x23b0b42: push   r14
    0x23b0b44: push   rbx
    0x23b0b45: mov    rbx,rdi
    0x23b0b48: mov    rax,QWORD PTR [rip+0x1769d79]        # 3b1a8c8 <vtable for GameEffects::Requirements::CityHasFullLoyalty+0xe8e48>
    0x23b0b4f: add    rax,0x10
    0x23b0b53: mov    QWORD PTR [rbx],rax
    0x23b0b56: lea    r14,[rbx+0x88]
    0x23b0b5d: mov    rdi,r14
    0x23b0b60: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b0b65: mov    rdi,r14
    0x23b0b68: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b0b6d: mov    rdi,rbx
    0x23b0b70: pop    rbx
    0x23b0b71: pop    r14
    0x23b0b73: pop    r15
    0x23b0b75: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b0b7a: mov    r15,rax
    0x23b0b7d: mov    rdi,r14
    0x23b0b80: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b0b85: mov    rdi,rbx
    0x23b0b88: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b0b8d: mov    rdi,r15
    0x23b0b90: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b0ba0: push   rbx
    0x23b0ba1: mov    rbx,rdi
    0x23b0ba4: call   1e23960 <GameEffects::Requirements::CityHasFullLoyalty::~CityHasFullLoyalty()@plt>
    0x23b0ba9: mov    rdi,rbx
    0x23b0bac: pop    rbx
    0x23b0bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b0b40);
}

} // namespace xp2::GameEffects::Requirements
