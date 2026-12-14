#include "xp2/GameEffects/Requirements/CityHasBuildingTier.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f1d00
const char * CityHasBuildingTier::GetTypeName() {
    /* XP2 assembly
    0x23f1d00: lea    rax,[rip+0xab3611]        # 2ea5318 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbe8>
    0x23f1d07: ret
    */
    xp2::unimplemented(0x23f1d00);
}

// XP2 pending 0x23f1d10
void CityHasBuildingTier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f1d10: ret
    */
    xp2::unimplemented(0x23f1d10);
}

// XP2 pending 0x23f1ef0
// XP2 pending 0x23f1f70
CityHasBuildingTier::~CityHasBuildingTier() {
    /* XP2 assembly
    0x23f1ef0: push   r15
    0x23f1ef2: push   r14
    0x23f1ef4: push   rbx
    0x23f1ef5: mov    r15,rdi
    0x23f1ef8: mov    rax,QWORD PTR [rip+0x172d001]        # 3b1ef00 <vtable for GameEffects::Requirements::CityHasBuildingTier+0xe7310>
    0x23f1eff: add    rax,0x10
    0x23f1f03: mov    QWORD PTR [r15],rax
    0x23f1f06: lea    r14,[r15+0x90]
    0x23f1f0d: mov    rdi,r14
    0x23f1f10: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f1f15: lea    rbx,[r15+0xa0]
    0x23f1f1c: mov    rdi,rbx
    0x23f1f1f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f1f24: mov    rdi,rbx
    0x23f1f27: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f1f2c: mov    rdi,r14
    0x23f1f2f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f1f34: mov    rdi,r15
    0x23f1f37: pop    rbx
    0x23f1f38: pop    r14
    0x23f1f3a: pop    r15
    0x23f1f3c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f1f41: mov    rbx,rax
    0x23f1f44: lea    rdi,[r15+0xa0]
    0x23f1f4b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f1f50: mov    rdi,r14
    0x23f1f53: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f1f58: mov    rdi,r15
    0x23f1f5b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f1f60: mov    rdi,rbx
    0x23f1f63: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23f1f70: push   rbx
    0x23f1f71: mov    rbx,rdi
    0x23f1f74: call   1eb98e0 <GameEffects::Requirements::CityHasBuildingTier::~CityHasBuildingTier()@plt>
    0x23f1f79: mov    rdi,rbx
    0x23f1f7c: pop    rbx
    0x23f1f7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23f1ef0);
}

} // namespace xp2::GameEffects::Requirements
