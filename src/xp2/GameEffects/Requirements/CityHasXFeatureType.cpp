#include "xp2/GameEffects/Requirements/CityHasXFeatureType.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b23e0
const char * CityHasXFeatureType::GetTypeName() {
    /* XP2 assembly
    0x23b23e0: lea    rax,[rip+0xaed4bb]        # 2e9f8a2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa172>
    0x23b23e7: ret
    */
    xp2::unimplemented(0x23b23e0);
}

// XP2 pending 0x23b23f0
void CityHasXFeatureType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b23f0: ret
    */
    xp2::unimplemented(0x23b23f0);
}

// XP2 pending 0x23b2600
// XP2 pending 0x23b2680
CityHasXFeatureType::~CityHasXFeatureType() {
    /* XP2 assembly
    0x23b2600: push   r15
    0x23b2602: push   r14
    0x23b2604: push   rbx
    0x23b2605: mov    r15,rdi
    0x23b2608: mov    rax,QWORD PTR [rip+0x175c3e1]        # 3b0e9f0 <vtable for GameEffects::Requirements::CityHasXFeatureType+0xdca90>
    0x23b260f: add    rax,0x10
    0x23b2613: mov    QWORD PTR [r15],rax
    0x23b2616: lea    r14,[r15+0x90]
    0x23b261d: mov    rdi,r14
    0x23b2620: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b2625: lea    rbx,[r15+0xa0]
    0x23b262c: mov    rdi,rbx
    0x23b262f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b2634: mov    rdi,rbx
    0x23b2637: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b263c: mov    rdi,r14
    0x23b263f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2644: mov    rdi,r15
    0x23b2647: pop    rbx
    0x23b2648: pop    r14
    0x23b264a: pop    r15
    0x23b264c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b2651: mov    rbx,rax
    0x23b2654: lea    rdi,[r15+0xa0]
    0x23b265b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2660: mov    rdi,r14
    0x23b2663: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2668: mov    rdi,r15
    0x23b266b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b2670: mov    rdi,rbx
    0x23b2673: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b2680: push   rbx
    0x23b2681: mov    rbx,rdi
    0x23b2684: call   1f07570 <GameEffects::Requirements::CityHasXFeatureType::~CityHasXFeatureType()@plt>
    0x23b2689: mov    rdi,rbx
    0x23b268c: pop    rbx
    0x23b268d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b2600);
}

} // namespace xp2::GameEffects::Requirements
