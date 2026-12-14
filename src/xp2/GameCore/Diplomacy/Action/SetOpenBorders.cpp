#include "xp2/GameCore/Diplomacy/Action/SetOpenBorders.hpp"

namespace xp2::GameCore::Diplomacy::Action {

// XP2 pending 0x290fcb0
SetOpenBorders::SetOpenBorders(GameCore::Diplomacy::Action::Types::Type eType) {
    /* XP2 assembly
    0x290fcb0: push   rbx
    0x290fcb1: mov    rbx,rdi
    0x290fcb4: call   1f061d0 <GameCore::Diplomacy::Action::Instance::Instance(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290fcb9: mov    rax,QWORD PTR [rip+0x1211fc8]        # 3b21c88 <vtable for GameCore::Diplomacy::Action::SetOpenBorders+0x5dc38>
    0x290fcc0: add    rax,0x10
    0x290fcc4: mov    QWORD PTR [rbx],rax
    0x290fcc7: mov    BYTE PTR [rbx+0x28],0x0
    0x290fccb: pop    rbx
    0x290fccc: ret
    */
    xp2::unimplemented(0x290fcb0);
}

// XP2 pending 0x290fcd0
void SetOpenBorders::ToVariants(xp2::Type<"Data::TypedVariantMap"> & kMap) const {
    /* XP2 assembly
    0x290fcd0: push   r14
    0x290fcd2: push   rbx
    0x290fcd3: push   rax
    0x290fcd4: mov    rbx,rsi
    0x290fcd7: mov    r14,rdi
    0x290fcda: call   1e718b0 <GameCore::Diplomacy::Action::Instance::ToVariants(Data::TypedVariantMap&) const@plt>
    0x290fcdf: mov    rax,QWORD PTR [rbx]
    0x290fce2: mov    rax,QWORD PTR [rax+0x88]
    0x290fce9: movzx  edx,BYTE PTR [r14+0x28]
    0x290fcee: mov    esi,0xa653b30
    0x290fcf3: mov    rdi,rbx
    0x290fcf6: add    rsp,0x8
    0x290fcfa: pop    rbx
    0x290fcfb: pop    r14
    0x290fcfd: jmp    rax
    */
    xp2::unimplemented(0x290fcd0);
}

// XP2 pending 0x290fd00
void SetOpenBorders::FromVariants(const xp2::Type<"Data::TypedVariantMap"> & kMap) {
    /* XP2 assembly
    0x290fd00: push   r14
    0x290fd02: push   rbx
    0x290fd03: push   rax
    0x290fd04: mov    rbx,rsi
    0x290fd07: mov    r14,rdi
    0x290fd0a: call   1e02290 <GameCore::Diplomacy::Action::Instance::FromVariants(Data::TypedVariantMap const&)@plt>
    0x290fd0f: mov    rax,QWORD PTR [rbx]
    0x290fd12: mov    esi,0xa653b30
    0x290fd17: mov    rdi,rbx
    0x290fd1a: call   QWORD PTR [rax+0x60]
    0x290fd1d: test   rax,rax
    0x290fd20: je     290fd2e
    0x290fd22: mov    rdi,rax
    0x290fd25: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x290fd2a: mov    BYTE PTR [r14+0x28],al
    0x290fd2e: add    rsp,0x8
    0x290fd32: pop    rbx
    0x290fd33: pop    r14
    0x290fd35: ret
    */
    xp2::unimplemented(0x290fd00);
}

// XP2 pending 0x2910000
GameCore::Diplomacy::Action::Instance * SetOpenBorders::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    /* XP2 assembly
    0x2910000: push   rbp
    0x2910001: push   r14
    0x2910003: push   rbx
    0x2910004: mov    ebp,edi
    0x2910006: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x291000b: mov    r14d,eax
    0x291000e: lea    rdx,[rip+0x61f582]        # 2f2f597 <typeinfo name for GameCore::Diplomacy::Action::SetFriend+0x27>
    0x2910015: mov    edi,0x30
    0x291001a: mov    ecx,0x79
    0x291001f: mov    r8d,0x33
    0x2910025: xor    r9d,r9d
    0x2910028: mov    esi,r14d
    0x291002b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2910030: mov    rbx,rax
    0x2910033: mov    rdi,rbx
    0x2910036: mov    esi,ebp
    0x2910038: call   1ee2940 <GameCore::Diplomacy::Action::SetOpenBorders::SetOpenBorders(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x291003d: mov    rax,rbx
    0x2910040: pop    rbx
    0x2910041: pop    r14
    0x2910043: pop    rbp
    0x2910044: ret
    0x2910045: mov    rbp,rax
    0x2910048: lea    rdx,[rip+0x61f548]        # 2f2f597 <typeinfo name for GameCore::Diplomacy::Action::SetFriend+0x27>
    0x291004f: mov    ecx,0x79
    0x2910054: mov    r8d,0x33
    0x291005a: xor    r9d,r9d
    0x291005d: mov    rdi,rbx
    0x2910060: mov    esi,r14d
    0x2910063: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2910068: mov    rdi,rbp
    0x291006b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2910000);
}

// XP2 pending 0x2910130
SetOpenBorders::~SetOpenBorders() {
    /* XP2 assembly
    0x2910130: push   rbx
    0x2910131: mov    rbx,rdi
    0x2910134: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x2910139: mov    rdi,rbx
    0x291013c: pop    rbx
    0x291013d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2910130);
}

} // namespace xp2::GameCore::Diplomacy::Action
