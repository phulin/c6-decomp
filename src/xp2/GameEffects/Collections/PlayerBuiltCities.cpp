#include "xp2/GameEffects/Collections/PlayerBuiltCities.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239e4d0
// XP2 pending 0x239e530
PlayerBuiltCities::~PlayerBuiltCities() {
    /* XP2 assembly
    0x239e4d0: push   r15
    0x239e4d2: push   r14
    0x239e4d4: push   rbx
    0x239e4d5: mov    rbx,rdi
    0x239e4d8: mov    rax,QWORD PTR [rip+0x1769ab9]        # 3b07f98 <vtable for GameEffects::Collections::PlayerBuiltCities+0xd6e88>
    0x239e4df: add    rax,0x10
    0x239e4e3: mov    QWORD PTR [rbx],rax
    0x239e4e6: lea    r14,[rbx+0x60]
    0x239e4ea: mov    rdi,r14
    0x239e4ed: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239e4f2: mov    rdi,r14
    0x239e4f5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239e4fa: mov    rdi,rbx
    0x239e4fd: pop    rbx
    0x239e4fe: pop    r14
    0x239e500: pop    r15
    0x239e502: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239e507: mov    r15,rax
    0x239e50a: mov    rdi,r14
    0x239e50d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239e512: mov    rdi,rbx
    0x239e515: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239e51a: mov    rdi,r15
    0x239e51d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239e530: push   rbx
    0x239e531: mov    rbx,rdi
    0x239e534: call   1f698a0 <GameEffects::Collections::PlayerBuiltCities::~PlayerBuiltCities()@plt>
    0x239e539: mov    rdi,rbx
    0x239e53c: pop    rbx
    0x239e53d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239e4d0);
}

// XP2 pending 0x239e560
void PlayerBuiltCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239e560: ret
    */
    xp2::unimplemented(0x239e560);
}

// XP2 pending 0x256b930
PlayerBuiltCities::PlayerBuiltCities() {
    /* XP2 assembly
    0x256b930: push   r14
    0x256b932: push   rbx
    0x256b933: push   rax
    0x256b934: mov    rbx,rdi
    0x256b937: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256b93c: mov    rax,QWORD PTR [rip+0x159c655]        # 3b07f98 <vtable for GameEffects::Collections::PlayerBuiltCities+0xd6e88>
    0x256b943: add    rax,0x10
    0x256b947: mov    QWORD PTR [rbx],rax
    0x256b94a: lea    rdi,[rbx+0x60]
    0x256b94e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256b953: add    rsp,0x8
    0x256b957: pop    rbx
    0x256b958: pop    r14
    0x256b95a: ret
    0x256b95b: mov    r14,rax
    0x256b95e: mov    rdi,rbx
    0x256b961: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256b966: mov    rdi,r14
    0x256b969: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x256b930);
}

} // namespace xp2::GameEffects::Collections
