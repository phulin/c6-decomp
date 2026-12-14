#include "xp2/GameCore/Diplomacy/Action/SetEmbassy.hpp"

namespace xp2::GameCore::Diplomacy::Action {

// XP2 pending 0x290f3b0
SetEmbassy::SetEmbassy(GameCore::Diplomacy::Action::Types::Type eType) {
    /* XP2 assembly
    0x290f3b0: push   rbx
    0x290f3b1: mov    rbx,rdi
    0x290f3b4: call   1f061d0 <GameCore::Diplomacy::Action::Instance::Instance(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290f3b9: mov    rax,QWORD PTR [rip+0x1209208]        # 3b185c8 <vtable for GameCore::Diplomacy::Action::SetEmbassy+0x54658>
    0x290f3c0: add    rax,0x10
    0x290f3c4: mov    QWORD PTR [rbx],rax
    0x290f3c7: mov    BYTE PTR [rbx+0x28],0x0
    0x290f3cb: pop    rbx
    0x290f3cc: ret
    */
    xp2::unimplemented(0x290f3b0);
}

// XP2 pending 0x290f3d0
void SetEmbassy::ToVariants(xp2::Type<"Data::TypedVariantMap"> & kMap) const {
    /* XP2 assembly
    0x290f3d0: push   r14
    0x290f3d2: push   rbx
    0x290f3d3: push   rax
    0x290f3d4: mov    rbx,rsi
    0x290f3d7: mov    r14,rdi
    0x290f3da: call   1e718b0 <GameCore::Diplomacy::Action::Instance::ToVariants(Data::TypedVariantMap&) const@plt>
    0x290f3df: mov    rax,QWORD PTR [rbx]
    0x290f3e2: mov    rax,QWORD PTR [rax+0x88]
    0x290f3e9: movzx  edx,BYTE PTR [r14+0x28]
    0x290f3ee: mov    esi,0xa653b30
    0x290f3f3: mov    rdi,rbx
    0x290f3f6: add    rsp,0x8
    0x290f3fa: pop    rbx
    0x290f3fb: pop    r14
    0x290f3fd: jmp    rax
    */
    xp2::unimplemented(0x290f3d0);
}

// XP2 pending 0x290f400
void SetEmbassy::FromVariants(const xp2::Type<"Data::TypedVariantMap"> & kMap) {
    /* XP2 assembly
    0x290f400: push   r14
    0x290f402: push   rbx
    0x290f403: push   rax
    0x290f404: mov    rbx,rsi
    0x290f407: mov    r14,rdi
    0x290f40a: call   1e02290 <GameCore::Diplomacy::Action::Instance::FromVariants(Data::TypedVariantMap const&)@plt>
    0x290f40f: mov    rax,QWORD PTR [rbx]
    0x290f412: mov    esi,0xa653b30
    0x290f417: mov    rdi,rbx
    0x290f41a: call   QWORD PTR [rax+0x60]
    0x290f41d: test   rax,rax
    0x290f420: je     290f42e
    0x290f422: mov    rdi,rax
    0x290f425: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x290f42a: mov    BYTE PTR [r14+0x28],al
    0x290f42e: add    rsp,0x8
    0x290f432: pop    rbx
    0x290f433: pop    r14
    0x290f435: ret
    */
    xp2::unimplemented(0x290f400);
}

// XP2 pending 0x290f6b0
GameCore::Diplomacy::Action::Instance * SetEmbassy::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    /* XP2 assembly
    0x290f6b0: push   rbp
    0x290f6b1: push   r14
    0x290f6b3: push   rbx
    0x290f6b4: mov    ebp,edi
    0x290f6b6: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x290f6bb: mov    r14d,eax
    0x290f6be: lea    rdx,[rip+0x61fda6]        # 2f2f46b <typeinfo name for GameCore::Diplomacy::Action::SetDenounced+0x2b>
    0x290f6c5: mov    edi,0x30
    0x290f6ca: mov    ecx,0x6f
    0x290f6cf: mov    r8d,0x33
    0x290f6d5: xor    r9d,r9d
    0x290f6d8: mov    esi,r14d
    0x290f6db: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x290f6e0: mov    rbx,rax
    0x290f6e3: mov    rdi,rbx
    0x290f6e6: mov    esi,ebp
    0x290f6e8: call   1e3bcb0 <GameCore::Diplomacy::Action::SetEmbassy::SetEmbassy(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290f6ed: mov    rax,rbx
    0x290f6f0: pop    rbx
    0x290f6f1: pop    r14
    0x290f6f3: pop    rbp
    0x290f6f4: ret
    0x290f6f5: mov    rbp,rax
    0x290f6f8: lea    rdx,[rip+0x61fd6c]        # 2f2f46b <typeinfo name for GameCore::Diplomacy::Action::SetDenounced+0x2b>
    0x290f6ff: mov    ecx,0x6f
    0x290f704: mov    r8d,0x33
    0x290f70a: xor    r9d,r9d
    0x290f70d: mov    rdi,rbx
    0x290f710: mov    esi,r14d
    0x290f713: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x290f718: mov    rdi,rbp
    0x290f71b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x290f6b0);
}

// XP2 pending 0x290f7e0
SetEmbassy::~SetEmbassy() {
    /* XP2 assembly
    0x290f7e0: push   rbx
    0x290f7e1: mov    rbx,rdi
    0x290f7e4: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x290f7e9: mov    rdi,rbx
    0x290f7ec: pop    rbx
    0x290f7ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x290f7e0);
}

} // namespace xp2::GameCore::Diplomacy::Action
