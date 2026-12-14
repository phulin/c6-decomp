#include "xp2/GameEffects/Requirements/CityIsPowered.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f2100
const char * CityIsPowered::GetTypeName() {
    /* XP2 assembly
    0x23f2100: lea    rax,[rip+0xab3256]        # 2ea535d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfc2d>
    0x23f2107: ret
    */
    xp2::unimplemented(0x23f2100);
}

// XP2 pending 0x23f2110
void CityIsPowered::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2110: ret
    */
    xp2::unimplemented(0x23f2110);
}

// XP2 pending 0x23f21d0
// XP2 pending 0x23f2230
CityIsPowered::~CityIsPowered() {
    /* XP2 assembly
    0x23f21d0: push   r15
    0x23f21d2: push   r14
    0x23f21d4: push   rbx
    0x23f21d5: mov    rbx,rdi
    0x23f21d8: mov    rax,QWORD PTR [rip+0x1723b61]        # 3b15d40 <vtable for GameEffects::Requirements::CityIsPowered+0xde080>
    0x23f21df: add    rax,0x10
    0x23f21e3: mov    QWORD PTR [rbx],rax
    0x23f21e6: lea    r14,[rbx+0x88]
    0x23f21ed: mov    rdi,r14
    0x23f21f0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f21f5: mov    rdi,r14
    0x23f21f8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f21fd: mov    rdi,rbx
    0x23f2200: pop    rbx
    0x23f2201: pop    r14
    0x23f2203: pop    r15
    0x23f2205: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f220a: mov    r15,rax
    0x23f220d: mov    rdi,r14
    0x23f2210: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f2215: mov    rdi,rbx
    0x23f2218: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f221d: mov    rdi,r15
    0x23f2220: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23f2230: push   rbx
    0x23f2231: mov    rbx,rdi
    0x23f2234: call   1f68e20 <GameEffects::Requirements::CityIsPowered::~CityIsPowered()@plt>
    0x23f2239: mov    rdi,rbx
    0x23f223c: pop    rbx
    0x23f223d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23f21d0);
}

} // namespace xp2::GameEffects::Requirements
