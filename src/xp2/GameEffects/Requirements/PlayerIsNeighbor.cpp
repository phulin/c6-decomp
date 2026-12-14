#include "xp2/GameEffects/Requirements/PlayerIsNeighbor.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2386520
const char * PlayerIsNeighbor::GetTypeName() {
    /* XP2 assembly
    0x2386520: lea    rax,[rip+0xb16543]        # 2e9ca6a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x733a>
    0x2386527: ret
    */
    xp2::unimplemented(0x2386520);
}

// XP2 pending 0x2386530
// XP2 pending 0x23865b0
PlayerIsNeighbor::~PlayerIsNeighbor() {
    /* XP2 assembly
    0x2386530: push   r15
    0x2386532: push   r14
    0x2386534: push   rbx
    0x2386535: mov    r15,rdi
    0x2386538: mov    rax,QWORD PTR [rip+0x178c6c1]        # 3b12c00 <vtable for GameEffects::Requirements::PlayerIsNeighbor+0xe56f0>
    0x238653f: add    rax,0x10
    0x2386543: mov    QWORD PTR [r15],rax
    0x2386546: lea    r14,[r15+0x88]
    0x238654d: mov    rdi,r14
    0x2386550: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2386555: lea    rbx,[r15+0x98]
    0x238655c: mov    rdi,rbx
    0x238655f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2386564: mov    rdi,rbx
    0x2386567: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238656c: mov    rdi,r14
    0x238656f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2386574: mov    rdi,r15
    0x2386577: pop    rbx
    0x2386578: pop    r14
    0x238657a: pop    r15
    0x238657c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2386581: mov    rbx,rax
    0x2386584: lea    rdi,[r15+0x98]
    0x238658b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2386590: mov    rdi,r14
    0x2386593: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2386598: mov    rdi,r15
    0x238659b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23865a0: mov    rdi,rbx
    0x23865a3: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23865b0: push   rbx
    0x23865b1: mov    rbx,rdi
    0x23865b4: call   1f40470 <GameEffects::Requirements::PlayerIsNeighbor::~PlayerIsNeighbor()@plt>
    0x23865b9: mov    rdi,rbx
    0x23865bc: pop    rbx
    0x23865bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2386530);
}

// XP2 pending 0x23865d0
void PlayerIsNeighbor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23865d0: ret
    */
    xp2::unimplemented(0x23865d0);
}

} // namespace xp2::GameEffects::Requirements
