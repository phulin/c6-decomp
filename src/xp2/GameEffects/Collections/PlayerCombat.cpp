#include "xp2/GameEffects/Collections/PlayerCombat.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x2341330
// XP2 pending 0x2341390
PlayerCombat::~PlayerCombat() {
    /* XP2 assembly
    0x2341330: push   r15
    0x2341332: push   r14
    0x2341334: push   rbx
    0x2341335: mov    rbx,rdi
    0x2341338: mov    rax,QWORD PTR [rip+0x17cb471]        # 3b0c7b0 <vtable for GameEffects::Collections::PlayerCombat+0xe3318>
    0x234133f: add    rax,0x10
    0x2341343: mov    QWORD PTR [rbx],rax
    0x2341346: lea    r14,[rbx+0x68]
    0x234134a: mov    rdi,r14
    0x234134d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2341352: mov    rdi,r14
    0x2341355: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x234135a: mov    rdi,rbx
    0x234135d: pop    rbx
    0x234135e: pop    r14
    0x2341360: pop    r15
    0x2341362: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2341367: mov    r15,rax
    0x234136a: mov    rdi,r14
    0x234136d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341372: mov    rdi,rbx
    0x2341375: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x234137a: mov    rdi,r15
    0x234137d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2341390: push   rbx
    0x2341391: mov    rbx,rdi
    0x2341394: call   1e54960 <GameEffects::Collections::PlayerCombat::~PlayerCombat()@plt>
    0x2341399: mov    rdi,rbx
    0x234139c: pop    rbx
    0x234139d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2341330);
}

// XP2 pending 0x23413c0
void PlayerCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23413c0: ret
    */
    xp2::unimplemented(0x23413c0);
}

// XP2 pending 0x2462890
PlayerCombat::PlayerCombat() {
    /* XP2 assembly
    0x2462890: push   r14
    0x2462892: push   rbx
    0x2462893: push   rax
    0x2462894: mov    rbx,rdi
    0x2462897: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x246289c: mov    rax,QWORD PTR [rip+0x16a9f0d]        # 3b0c7b0 <vtable for GameEffects::Collections::PlayerCombat+0xe3318>
    0x24628a3: add    rax,0x10
    0x24628a7: mov    QWORD PTR [rbx],rax
    0x24628aa: lea    rdi,[rbx+0x68]
    0x24628ae: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24628b3: add    rsp,0x8
    0x24628b7: pop    rbx
    0x24628b8: pop    r14
    0x24628ba: ret
    0x24628bb: mov    r14,rax
    0x24628be: mov    rdi,rbx
    0x24628c1: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x24628c6: mov    rdi,r14
    0x24628c9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2462890);
}

} // namespace xp2::GameEffects::Collections
