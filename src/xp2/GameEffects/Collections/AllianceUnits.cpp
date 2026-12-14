#include "xp2/GameEffects/Collections/AllianceUnits.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239ade0
// XP2 pending 0x239ae50
AllianceUnits::~AllianceUnits() {
    /* XP2 assembly
    0x239ade0: push   r15
    0x239ade2: push   r14
    0x239ade4: push   rbx
    0x239ade5: mov    r15,rdi
    0x239ade8: mov    rax,QWORD PTR [rip+0x176c791]        # 3b07580 <vtable for GameEffects::Collections::AllianceUnits+0xd6aa0>
    0x239adef: add    rax,0x10
    0x239adf3: mov    QWORD PTR [r15],rax
    0x239adf6: lea    r14,[r15+0x58]
    0x239adfa: mov    rdi,r14
    0x239adfd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239ae02: lea    rbx,[r15+0x68]
    0x239ae06: mov    rdi,rbx
    0x239ae09: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239ae0e: mov    rdi,rbx
    0x239ae11: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239ae16: mov    rdi,r14
    0x239ae19: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239ae1e: mov    rdi,r15
    0x239ae21: pop    rbx
    0x239ae22: pop    r14
    0x239ae24: pop    r15
    0x239ae26: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239ae2b: mov    rbx,rax
    0x239ae2e: lea    rdi,[r15+0x68]
    0x239ae32: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239ae37: mov    rdi,r14
    0x239ae3a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239ae3f: mov    rdi,r15
    0x239ae42: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239ae47: mov    rdi,rbx
    0x239ae4a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239ae50: push   rbx
    0x239ae51: mov    rbx,rdi
    0x239ae54: call   1ea6f60 <GameEffects::Collections::AllianceUnits::~AllianceUnits()@plt>
    0x239ae59: mov    rdi,rbx
    0x239ae5c: pop    rbx
    0x239ae5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239ade0);
}

// XP2 pending 0x239ae80
void AllianceUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239ae80: ret
    */
    xp2::unimplemented(0x239ae80);
}

// XP2 pending 0x25657c0
AllianceUnits::AllianceUnits() {
    /* XP2 assembly
    0x25657c0: push   r15
    0x25657c2: push   r14
    0x25657c4: push   rbx
    0x25657c5: mov    rbx,rdi
    0x25657c8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x25657cd: mov    rax,QWORD PTR [rip+0x15a1dac]        # 3b07580 <vtable for GameEffects::Collections::AllianceUnits+0xd6aa0>
    0x25657d4: add    rax,0x10
    0x25657d8: mov    QWORD PTR [rbx],rax
    0x25657db: lea    r14,[rbx+0x58]
    0x25657df: mov    rdi,r14
    0x25657e2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25657e7: lea    rdi,[rbx+0x68]
    0x25657eb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25657f0: pop    rbx
    0x25657f1: pop    r14
    0x25657f3: pop    r15
    0x25657f5: ret
    0x25657f6: mov    r15,rax
    0x25657f9: mov    rdi,r14
    0x25657fc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2565801: jmp    2565806
    0x2565803: mov    r15,rax
    0x2565806: mov    rdi,rbx
    0x2565809: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256580e: mov    rdi,r15
    0x2565811: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x25657c0);
}

} // namespace xp2::GameEffects::Collections
