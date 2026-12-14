#include "xp2/GameEffects/Collections/UnitCombat.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x2343340
// XP2 pending 0x23433a0
UnitCombat::~UnitCombat() {
    /* XP2 assembly
    0x2343340: push   r15
    0x2343342: push   r14
    0x2343344: push   rbx
    0x2343345: mov    rbx,rdi
    0x2343348: mov    rax,QWORD PTR [rip+0x17dea09]        # 3b21d58 <vtable for GameEffects::Collections::UnitCombat+0xf83b0>
    0x234334f: add    rax,0x10
    0x2343353: mov    QWORD PTR [rbx],rax
    0x2343356: lea    r14,[rbx+0x68]
    0x234335a: mov    rdi,r14
    0x234335d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2343362: mov    rdi,r14
    0x2343365: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x234336a: mov    rdi,rbx
    0x234336d: pop    rbx
    0x234336e: pop    r14
    0x2343370: pop    r15
    0x2343372: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2343377: mov    r15,rax
    0x234337a: mov    rdi,r14
    0x234337d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2343382: mov    rdi,rbx
    0x2343385: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x234338a: mov    rdi,r15
    0x234338d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23433a0: push   rbx
    0x23433a1: mov    rbx,rdi
    0x23433a4: call   1e7aef0 <GameEffects::Collections::UnitCombat::~UnitCombat()@plt>
    0x23433a9: mov    rdi,rbx
    0x23433ac: pop    rbx
    0x23433ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2343340);
}

// XP2 pending 0x23433d0
void UnitCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23433d0: ret
    */
    xp2::unimplemented(0x23433d0);
}

} // namespace xp2::GameEffects::Collections
