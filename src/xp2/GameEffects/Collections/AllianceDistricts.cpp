#include "xp2/GameEffects/Collections/AllianceDistricts.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x2399a20
// XP2 pending 0x2399a90
AllianceDistricts::~AllianceDistricts() {
    /* XP2 assembly
    0x2399a20: push   r15
    0x2399a22: push   r14
    0x2399a24: push   rbx
    0x2399a25: mov    r15,rdi
    0x2399a28: mov    rax,QWORD PTR [rip+0x177d349]        # 3b16d78 <vtable for GameEffects::Collections::AllianceDistricts+0xe64d8>
    0x2399a2f: add    rax,0x10
    0x2399a33: mov    QWORD PTR [r15],rax
    0x2399a36: lea    r14,[r15+0x58]
    0x2399a3a: mov    rdi,r14
    0x2399a3d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2399a42: lea    rbx,[r15+0x68]
    0x2399a46: mov    rdi,rbx
    0x2399a49: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2399a4e: mov    rdi,rbx
    0x2399a51: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399a56: mov    rdi,r14
    0x2399a59: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399a5e: mov    rdi,r15
    0x2399a61: pop    rbx
    0x2399a62: pop    r14
    0x2399a64: pop    r15
    0x2399a66: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2399a6b: mov    rbx,rax
    0x2399a6e: lea    rdi,[r15+0x68]
    0x2399a72: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399a77: mov    rdi,r14
    0x2399a7a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399a7f: mov    rdi,r15
    0x2399a82: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2399a87: mov    rdi,rbx
    0x2399a8a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2399a90: push   rbx
    0x2399a91: mov    rbx,rdi
    0x2399a94: call   1f9da90 <GameEffects::Collections::AllianceDistricts::~AllianceDistricts()@plt>
    0x2399a99: mov    rdi,rbx
    0x2399a9c: pop    rbx
    0x2399a9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2399a20);
}

// XP2 pending 0x2399ac0
void AllianceDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2399ac0: ret
    */
    xp2::unimplemented(0x2399ac0);
}

// XP2 pending 0x2563120
AllianceDistricts::AllianceDistricts() {
    /* XP2 assembly
    0x2563120: push   r15
    0x2563122: push   r14
    0x2563124: push   rbx
    0x2563125: mov    rbx,rdi
    0x2563128: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256312d: mov    rax,QWORD PTR [rip+0x15b3c44]        # 3b16d78 <vtable for GameEffects::Collections::AllianceDistricts+0xe64d8>
    0x2563134: add    rax,0x10
    0x2563138: mov    QWORD PTR [rbx],rax
    0x256313b: lea    r14,[rbx+0x58]
    0x256313f: mov    rdi,r14
    0x2563142: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2563147: lea    rdi,[rbx+0x68]
    0x256314b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2563150: pop    rbx
    0x2563151: pop    r14
    0x2563153: pop    r15
    0x2563155: ret
    0x2563156: mov    r15,rax
    0x2563159: mov    rdi,r14
    0x256315c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2563161: jmp    2563166
    0x2563163: mov    r15,rax
    0x2563166: mov    rdi,rbx
    0x2563169: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256316e: mov    rdi,r15
    0x2563171: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2563120);
}

} // namespace xp2::GameEffects::Collections
