#include "xp2/GameEffects/Collections/PlayerDistricts.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239f430
// XP2 pending 0x239f4a0
PlayerDistricts::~PlayerDistricts() {
    /* XP2 assembly
    0x239f430: push   r15
    0x239f432: push   r14
    0x239f434: push   rbx
    0x239f435: mov    r15,rdi
    0x239f438: mov    rax,QWORD PTR [rip+0x177c6c9]        # 3b1bb08 <vtable for GameEffects::Collections::PlayerDistricts+0xea7b8>
    0x239f43f: add    rax,0x10
    0x239f443: mov    QWORD PTR [r15],rax
    0x239f446: lea    r14,[r15+0x58]
    0x239f44a: mov    rdi,r14
    0x239f44d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239f452: lea    rbx,[r15+0x68]
    0x239f456: mov    rdi,rbx
    0x239f459: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239f45e: mov    rdi,rbx
    0x239f461: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239f466: mov    rdi,r14
    0x239f469: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239f46e: mov    rdi,r15
    0x239f471: pop    rbx
    0x239f472: pop    r14
    0x239f474: pop    r15
    0x239f476: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239f47b: mov    rbx,rax
    0x239f47e: lea    rdi,[r15+0x68]
    0x239f482: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239f487: mov    rdi,r14
    0x239f48a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239f48f: mov    rdi,r15
    0x239f492: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239f497: mov    rdi,rbx
    0x239f49a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239f4a0: push   rbx
    0x239f4a1: mov    rbx,rdi
    0x239f4a4: call   1f22ae0 <GameEffects::Collections::PlayerDistricts::~PlayerDistricts()@plt>
    0x239f4a9: mov    rdi,rbx
    0x239f4ac: pop    rbx
    0x239f4ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239f430);
}

// XP2 pending 0x239f4d0
void PlayerDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239f4d0: ret
    */
    xp2::unimplemented(0x239f4d0);
}

// XP2 pending 0x256dee0
PlayerDistricts::PlayerDistricts() {
    /* XP2 assembly
    0x256dee0: push   r15
    0x256dee2: push   r14
    0x256dee4: push   rbx
    0x256dee5: mov    rbx,rdi
    0x256dee8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256deed: mov    rax,QWORD PTR [rip+0x15adc14]        # 3b1bb08 <vtable for GameEffects::Collections::PlayerDistricts+0xea7b8>
    0x256def4: add    rax,0x10
    0x256def8: mov    QWORD PTR [rbx],rax
    0x256defb: lea    r14,[rbx+0x58]
    0x256deff: mov    rdi,r14
    0x256df02: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256df07: lea    rdi,[rbx+0x68]
    0x256df0b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256df10: pop    rbx
    0x256df11: pop    r14
    0x256df13: pop    r15
    0x256df15: ret
    0x256df16: mov    r15,rax
    0x256df19: mov    rdi,r14
    0x256df1c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256df21: jmp    256df26
    0x256df23: mov    r15,rax
    0x256df26: mov    rdi,rbx
    0x256df29: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256df2e: mov    rdi,r15
    0x256df31: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x256dee0);
}

} // namespace xp2::GameEffects::Collections
