#include "xp2/GameEffects/Requirements/FriendlyCityOccupied.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2379dd0
void FriendlyCityOccupied::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2379dd0: ret
    */
    xp2::unimplemented(0x2379dd0);
}

// XP2 pending 0x2379e90
// XP2 pending 0x2379ef0
FriendlyCityOccupied::~FriendlyCityOccupied() {
    /* XP2 assembly
    0x2379e90: push   r15
    0x2379e92: push   r14
    0x2379e94: push   rbx
    0x2379e95: mov    rbx,rdi
    0x2379e98: mov    rax,QWORD PTR [rip+0x17a5b81]        # 3b1fa20 <vtable for GameEffects::Requirements::FriendlyCityOccupied+0xf4590>
    0x2379e9f: add    rax,0x10
    0x2379ea3: mov    QWORD PTR [rbx],rax
    0x2379ea6: lea    r14,[rbx+0x88]
    0x2379ead: mov    rdi,r14
    0x2379eb0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2379eb5: mov    rdi,r14
    0x2379eb8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2379ebd: mov    rdi,rbx
    0x2379ec0: pop    rbx
    0x2379ec1: pop    r14
    0x2379ec3: pop    r15
    0x2379ec5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2379eca: mov    r15,rax
    0x2379ecd: mov    rdi,r14
    0x2379ed0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2379ed5: mov    rdi,rbx
    0x2379ed8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2379edd: mov    rdi,r15
    0x2379ee0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2379ef0: push   rbx
    0x2379ef1: mov    rbx,rdi
    0x2379ef4: call   1e59de0 <GameEffects::Requirements::FriendlyCityOccupied::~FriendlyCityOccupied()@plt>
    0x2379ef9: mov    rdi,rbx
    0x2379efc: pop    rbx
    0x2379efd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2379e90);
}

} // namespace xp2::GameEffects::Requirements
