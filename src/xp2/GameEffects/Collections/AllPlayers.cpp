#include "xp2/GameEffects/Collections/AllPlayers.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x233e730
// XP2 pending 0x233e7d0
AllPlayers::~AllPlayers() {
    /* XP2 assembly
    0x233e730: push   r15
    0x233e732: push   r14
    0x233e734: push   r12
    0x233e736: push   rbx
    0x233e737: push   rax
    0x233e738: mov    r12,rdi
    0x233e73b: mov    rax,QWORD PTR [rip+0x17e152e]        # 3b1fc70 <vtable for GameEffects::Collections::AllPlayers+0xf6e98>
    0x233e742: add    rax,0x10
    0x233e746: mov    QWORD PTR [r12],rax
    0x233e74a: lea    r14,[r12+0x68]
    0x233e74f: mov    rdi,r14
    0x233e752: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233e757: lea    r15,[r12+0x58]
    0x233e75c: mov    rdi,r15
    0x233e75f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233e764: lea    rbx,[r12+0x78]
    0x233e769: mov    rdi,rbx
    0x233e76c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233e771: mov    rdi,rbx
    0x233e774: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e779: mov    rdi,r14
    0x233e77c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e781: mov    rdi,r15
    0x233e784: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e789: mov    rdi,r12
    0x233e78c: add    rsp,0x8
    0x233e790: pop    rbx
    0x233e791: pop    r12
    0x233e793: pop    r14
    0x233e795: pop    r15
    0x233e797: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233e79c: mov    rbx,rax
    0x233e79f: lea    rdi,[r12+0x78]
    0x233e7a4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e7a9: mov    rdi,r14
    0x233e7ac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e7b1: lea    rdi,[r12+0x58]
    0x233e7b6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e7bb: mov    rdi,r12
    0x233e7be: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233e7c3: mov    rdi,rbx
    0x233e7c6: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x233e7d0: push   rbx
    0x233e7d1: mov    rbx,rdi
    0x233e7d4: call   1f32b70 <GameEffects::Collections::AllPlayers::~AllPlayers()@plt>
    0x233e7d9: mov    rdi,rbx
    0x233e7dc: pop    rbx
    0x233e7dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x233e730);
}

// XP2 pending 0x233e800
void AllPlayers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x233e800: ret
    */
    xp2::unimplemented(0x233e800);
}

// XP2 pending 0x2459290
AllPlayers::AllPlayers() {
    /* XP2 assembly
    0x2459290: push   r15
    0x2459292: push   r14
    0x2459294: push   r12
    0x2459296: push   rbx
    0x2459297: push   rax
    0x2459298: mov    rbx,rdi
    0x245929b: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x24592a0: mov    rax,QWORD PTR [rip+0x16c69c9]        # 3b1fc70 <vtable for GameEffects::Collections::AllPlayers+0xf6e98>
    0x24592a7: add    rax,0x10
    0x24592ab: mov    QWORD PTR [rbx],rax
    0x24592ae: lea    r14,[rbx+0x58]
    0x24592b2: mov    rdi,r14
    0x24592b5: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24592ba: lea    r12,[rbx+0x68]
    0x24592be: mov    rdi,r12
    0x24592c1: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24592c6: lea    rdi,[rbx+0x78]
    0x24592ca: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24592cf: add    rsp,0x8
    0x24592d3: pop    rbx
    0x24592d4: pop    r12
    0x24592d6: pop    r14
    0x24592d8: pop    r15
    0x24592da: ret
    0x24592db: mov    r15,rax
    0x24592de: mov    rdi,r12
    0x24592e1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x24592e6: jmp    24592eb
    0x24592e8: mov    r15,rax
    0x24592eb: mov    rdi,r14
    0x24592ee: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x24592f3: jmp    24592f8
    0x24592f5: mov    r15,rax
    0x24592f8: mov    rdi,rbx
    0x24592fb: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2459300: mov    rdi,r15
    0x2459303: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2459290);
}

} // namespace xp2::GameEffects::Collections
