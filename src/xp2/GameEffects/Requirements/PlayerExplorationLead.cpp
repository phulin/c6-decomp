#include "xp2/GameEffects/Requirements/PlayerExplorationLead.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237e750
const char * PlayerExplorationLead::GetTypeName() {
    /* XP2 assembly
    0x237e750: lea    rax,[rip+0xb1dd16]        # 2e9c46d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6d3d>
    0x237e757: ret
    */
    xp2::unimplemented(0x237e750);
}

// XP2 pending 0x237e760
void PlayerExplorationLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237e760: ret
    */
    xp2::unimplemented(0x237e760);
}

// XP2 pending 0x237e900
// XP2 pending 0x237e960
PlayerExplorationLead::~PlayerExplorationLead() {
    /* XP2 assembly
    0x237e900: push   r15
    0x237e902: push   r14
    0x237e904: push   rbx
    0x237e905: mov    rbx,rdi
    0x237e908: mov    rax,QWORD PTR [rip+0x17a2ce9]        # 3b215f8 <vtable for GameEffects::Requirements::PlayerExplorationLead+0xf5538>
    0x237e90f: add    rax,0x10
    0x237e913: mov    QWORD PTR [rbx],rax
    0x237e916: lea    r14,[rbx+0x90]
    0x237e91d: mov    rdi,r14
    0x237e920: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237e925: mov    rdi,r14
    0x237e928: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237e92d: mov    rdi,rbx
    0x237e930: pop    rbx
    0x237e931: pop    r14
    0x237e933: pop    r15
    0x237e935: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237e93a: mov    r15,rax
    0x237e93d: mov    rdi,r14
    0x237e940: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237e945: mov    rdi,rbx
    0x237e948: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237e94d: mov    rdi,r15
    0x237e950: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x237e960: push   rbx
    0x237e961: mov    rbx,rdi
    0x237e964: call   1f22e80 <GameEffects::Requirements::PlayerExplorationLead::~PlayerExplorationLead()@plt>
    0x237e969: mov    rdi,rbx
    0x237e96c: pop    rbx
    0x237e96d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x237e900);
}

} // namespace xp2::GameEffects::Requirements
