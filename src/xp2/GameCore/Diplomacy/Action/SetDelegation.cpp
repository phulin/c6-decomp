#include "xp2/GameCore/Diplomacy/Action/SetDelegation.hpp"

namespace xp2::GameCore::Diplomacy::Action {

// XP2 pending 0x290eb00
SetDelegation::SetDelegation(GameCore::Diplomacy::Action::Types::Type eType) {
    /* XP2 assembly
    0x290eb00: push   rbx
    0x290eb01: mov    rbx,rdi
    0x290eb04: call   1f061d0 <GameCore::Diplomacy::Action::Instance::Instance(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290eb09: mov    rax,QWORD PTR [rip+0x120ec88]        # 3b1d798 <vtable for GameCore::Diplomacy::Action::SetDelegation+0x59908>
    0x290eb10: add    rax,0x10
    0x290eb14: mov    QWORD PTR [rbx],rax
    0x290eb17: mov    BYTE PTR [rbx+0x28],0x0
    0x290eb1b: pop    rbx
    0x290eb1c: ret
    */
    xp2::unimplemented(0x290eb00);
}

// XP2 pending 0x290eea0
GameCore::Diplomacy::Action::Instance * SetDelegation::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    /* XP2 assembly
    0x290eea0: push   rbp
    0x290eea1: push   r14
    0x290eea3: push   rbx
    0x290eea4: mov    ebp,edi
    0x290eea6: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x290eeab: mov    r14d,eax
    0x290eeae: lea    rdx,[rip+0x620492]        # 2f2f347 <typeinfo name for GameCore::Diplomacy::Action::SetAllied+0x27>
    0x290eeb5: mov    edi,0x30
    0x290eeba: mov    ecx,0x7c
    0x290eebf: mov    r8d,0x33
    0x290eec5: xor    r9d,r9d
    0x290eec8: mov    esi,r14d
    0x290eecb: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x290eed0: mov    rbx,rax
    0x290eed3: mov    rdi,rbx
    0x290eed6: mov    esi,ebp
    0x290eed8: call   1e04610 <GameCore::Diplomacy::Action::SetDelegation::SetDelegation(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290eedd: mov    rax,rbx
    0x290eee0: pop    rbx
    0x290eee1: pop    r14
    0x290eee3: pop    rbp
    0x290eee4: ret
    0x290eee5: mov    rbp,rax
    0x290eee8: lea    rdx,[rip+0x620458]        # 2f2f347 <typeinfo name for GameCore::Diplomacy::Action::SetAllied+0x27>
    0x290eeef: mov    ecx,0x7c
    0x290eef4: mov    r8d,0x33
    0x290eefa: xor    r9d,r9d
    0x290eefd: mov    rdi,rbx
    0x290ef00: mov    esi,r14d
    0x290ef03: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x290ef08: mov    rdi,rbp
    0x290ef0b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x290eea0);
}

// XP2 pending 0x290efd0
SetDelegation::~SetDelegation() {
    /* XP2 assembly
    0x290efd0: push   rbx
    0x290efd1: mov    rbx,rdi
    0x290efd4: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x290efd9: mov    rdi,rbx
    0x290efdc: pop    rbx
    0x290efdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x290efd0);
}

} // namespace xp2::GameCore::Diplomacy::Action
