#include "xp2/GameEffects/Requirements/UnitAdjacentToOwnerTerritory.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2395ef0
void UnitAdjacentToOwnerTerritory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2395ef0: ret
    */
    xp2::unimplemented(0x2395ef0);
}

// XP2 pending 0x2395fd0
// XP2 pending 0x2396030
UnitAdjacentToOwnerTerritory::~UnitAdjacentToOwnerTerritory() {
    /* XP2 assembly
    0x2395fd0: push   r15
    0x2395fd2: push   r14
    0x2395fd4: push   rbx
    0x2395fd5: mov    rbx,rdi
    0x2395fd8: mov    rax,QWORD PTR [rip+0x17708d9]        # 3b068b8 <vtable for GameEffects::Requirements::UnitAdjacentToOwnerTerritory+0xd69a8>
    0x2395fdf: add    rax,0x10
    0x2395fe3: mov    QWORD PTR [rbx],rax
    0x2395fe6: lea    r14,[rbx+0x88]
    0x2395fed: mov    rdi,r14
    0x2395ff0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2395ff5: mov    rdi,r14
    0x2395ff8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2395ffd: mov    rdi,rbx
    0x2396000: pop    rbx
    0x2396001: pop    r14
    0x2396003: pop    r15
    0x2396005: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239600a: mov    r15,rax
    0x239600d: mov    rdi,r14
    0x2396010: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2396015: mov    rdi,rbx
    0x2396018: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239601d: mov    rdi,r15
    0x2396020: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2396030: push   rbx
    0x2396031: mov    rbx,rdi
    0x2396034: call   1fa70a0 <GameEffects::Requirements::UnitAdjacentToOwnerTerritory::~UnitAdjacentToOwnerTerritory()@plt>
    0x2396039: mov    rdi,rbx
    0x239603c: pop    rbx
    0x239603d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2395fd0);
}

} // namespace xp2::GameEffects::Requirements
