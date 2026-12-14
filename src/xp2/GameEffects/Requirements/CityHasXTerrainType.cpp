#include "xp2/GameEffects/Requirements/CityHasXTerrainType.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b3070
const char * CityHasXTerrainType::GetTypeName() {
    /* XP2 assembly
    0x23b3070: lea    rax,[rip+0xaec8e6]        # 2e9f95d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa22d>
    0x23b3077: ret
    */
    xp2::unimplemented(0x23b3070);
}

// XP2 pending 0x23b3080
void CityHasXTerrainType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b3080: ret
    */
    xp2::unimplemented(0x23b3080);
}

// XP2 pending 0x23b32c0
// XP2 pending 0x23b3340
CityHasXTerrainType::~CityHasXTerrainType() {
    /* XP2 assembly
    0x23b32c0: push   r15
    0x23b32c2: push   r14
    0x23b32c4: push   rbx
    0x23b32c5: mov    r15,rdi
    0x23b32c8: mov    rax,QWORD PTR [rip+0x176d499]        # 3b20768 <vtable for GameEffects::Requirements::CityHasXTerrainType+0xee598>
    0x23b32cf: add    rax,0x10
    0x23b32d3: mov    QWORD PTR [r15],rax
    0x23b32d6: lea    r14,[r15+0x98]
    0x23b32dd: mov    rdi,r14
    0x23b32e0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b32e5: lea    rbx,[r15+0xa8]
    0x23b32ec: mov    rdi,rbx
    0x23b32ef: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b32f4: mov    rdi,rbx
    0x23b32f7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b32fc: mov    rdi,r14
    0x23b32ff: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3304: mov    rdi,r15
    0x23b3307: pop    rbx
    0x23b3308: pop    r14
    0x23b330a: pop    r15
    0x23b330c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b3311: mov    rbx,rax
    0x23b3314: lea    rdi,[r15+0xa8]
    0x23b331b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3320: mov    rdi,r14
    0x23b3323: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3328: mov    rdi,r15
    0x23b332b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b3330: mov    rdi,rbx
    0x23b3333: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b3340: push   rbx
    0x23b3341: mov    rbx,rdi
    0x23b3344: call   1e63350 <GameEffects::Requirements::CityHasXTerrainType::~CityHasXTerrainType()@plt>
    0x23b3349: mov    rdi,rbx
    0x23b334c: pop    rbx
    0x23b334d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b32c0);
}

} // namespace xp2::GameEffects::Requirements
