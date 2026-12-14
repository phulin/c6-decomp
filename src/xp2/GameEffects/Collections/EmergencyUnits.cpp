#include "xp2/GameEffects/Collections/EmergencyUnits.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239da40
// XP2 pending 0x239dab0
EmergencyUnits::~EmergencyUnits() {
    /* XP2 assembly
    0x239da40: push   r15
    0x239da42: push   r14
    0x239da44: push   rbx
    0x239da45: mov    r15,rdi
    0x239da48: mov    rax,QWORD PTR [rip+0x1771211]        # 3b0ec60 <vtable for GameEffects::Collections::EmergencyUnits+0xddc70>
    0x239da4f: add    rax,0x10
    0x239da53: mov    QWORD PTR [r15],rax
    0x239da56: lea    r14,[r15+0x58]
    0x239da5a: mov    rdi,r14
    0x239da5d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239da62: lea    rbx,[r15+0x68]
    0x239da66: mov    rdi,rbx
    0x239da69: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239da6e: mov    rdi,rbx
    0x239da71: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239da76: mov    rdi,r14
    0x239da79: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239da7e: mov    rdi,r15
    0x239da81: pop    rbx
    0x239da82: pop    r14
    0x239da84: pop    r15
    0x239da86: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239da8b: mov    rbx,rax
    0x239da8e: lea    rdi,[r15+0x68]
    0x239da92: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239da97: mov    rdi,r14
    0x239da9a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239da9f: mov    rdi,r15
    0x239daa2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239daa7: mov    rdi,rbx
    0x239daaa: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239dab0: push   rbx
    0x239dab1: mov    rbx,rdi
    0x239dab4: call   1eccb80 <GameEffects::Collections::EmergencyUnits::~EmergencyUnits()@plt>
    0x239dab9: mov    rdi,rbx
    0x239dabc: pop    rbx
    0x239dabd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239da40);
}

// XP2 pending 0x239dae0
void EmergencyUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239dae0: ret
    */
    xp2::unimplemented(0x239dae0);
}

// XP2 pending 0x256a790
EmergencyUnits::EmergencyUnits() {
    /* XP2 assembly
    0x256a790: push   r15
    0x256a792: push   r14
    0x256a794: push   rbx
    0x256a795: mov    rbx,rdi
    0x256a798: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256a79d: mov    rax,QWORD PTR [rip+0x15a44bc]        # 3b0ec60 <vtable for GameEffects::Collections::EmergencyUnits+0xddc70>
    0x256a7a4: add    rax,0x10
    0x256a7a8: mov    QWORD PTR [rbx],rax
    0x256a7ab: lea    r14,[rbx+0x58]
    0x256a7af: mov    rdi,r14
    0x256a7b2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256a7b7: lea    rdi,[rbx+0x68]
    0x256a7bb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256a7c0: pop    rbx
    0x256a7c1: pop    r14
    0x256a7c3: pop    r15
    0x256a7c5: ret
    0x256a7c6: mov    r15,rax
    0x256a7c9: mov    rdi,r14
    0x256a7cc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256a7d1: jmp    256a7d6
    0x256a7d3: mov    r15,rax
    0x256a7d6: mov    rdi,rbx
    0x256a7d9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256a7de: mov    rdi,r15
    0x256a7e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x256a790);
}

} // namespace xp2::GameEffects::Collections
