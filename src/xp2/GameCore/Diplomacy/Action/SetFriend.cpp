#include "xp2/GameCore/Diplomacy/Action/SetFriend.hpp"

namespace xp2::GameCore::Diplomacy::Action {

// XP2 pending 0x290f800
SetFriend::SetFriend(GameCore::Diplomacy::Action::Types::Type eType) {
    /* XP2 assembly
    0x290f800: push   rbx
    0x290f801: mov    rbx,rdi
    0x290f804: call   1f061d0 <GameCore::Diplomacy::Action::Instance::Instance(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290f809: mov    rax,QWORD PTR [rip+0x11facb0]        # 3b0a4c0 <vtable for GameCore::Diplomacy::Action::SetFriend+0x464e0>
    0x290f810: add    rax,0x10
    0x290f814: mov    QWORD PTR [rbx],rax
    0x290f817: mov    WORD PTR [rbx+0x28],0x0
    0x290f81d: pop    rbx
    0x290f81e: ret
    */
    xp2::unimplemented(0x290f800);
}

// XP2 pending 0x290fb30
GameCore::Diplomacy::Action::Instance * SetFriend::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    /* XP2 assembly
    0x290fb30: push   rbp
    0x290fb31: push   r14
    0x290fb33: push   rbx
    0x290fb34: mov    ebp,edi
    0x290fb36: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x290fb3b: mov    r14d,eax
    0x290fb3e: lea    rdx,[rip+0x61f9b4]        # 2f2f4f9 <typeinfo name for GameCore::Diplomacy::Action::SetEmbassy+0x29>
    0x290fb45: mov    edi,0x30
    0x290fb4a: mov    ecx,0x76
    0x290fb4f: mov    r8d,0x33
    0x290fb55: xor    r9d,r9d
    0x290fb58: mov    esi,r14d
    0x290fb5b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x290fb60: mov    rbx,rax
    0x290fb63: mov    rdi,rbx
    0x290fb66: mov    esi,ebp
    0x290fb68: call   1f1d180 <GameCore::Diplomacy::Action::SetFriend::SetFriend(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290fb6d: mov    rax,rbx
    0x290fb70: pop    rbx
    0x290fb71: pop    r14
    0x290fb73: pop    rbp
    0x290fb74: ret
    0x290fb75: mov    rbp,rax
    0x290fb78: lea    rdx,[rip+0x61f97a]        # 2f2f4f9 <typeinfo name for GameCore::Diplomacy::Action::SetEmbassy+0x29>
    0x290fb7f: mov    ecx,0x76
    0x290fb84: mov    r8d,0x33
    0x290fb8a: xor    r9d,r9d
    0x290fb8d: mov    rdi,rbx
    0x290fb90: mov    esi,r14d
    0x290fb93: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x290fb98: mov    rdi,rbp
    0x290fb9b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x290fb30);
}

// XP2 pending 0x290fc90
SetFriend::~SetFriend() {
    /* XP2 assembly
    0x290fc90: push   rbx
    0x290fc91: mov    rbx,rdi
    0x290fc94: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x290fc99: mov    rdi,rbx
    0x290fc9c: pop    rbx
    0x290fc9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x290fc90);
}

} // namespace xp2::GameCore::Diplomacy::Action
