#include "xp2/GameCore/Diplomacy/Action/RenewAlliance.hpp"

namespace xp2::GameCore::Diplomacy::Action {

// XP2 pending 0x290e450
RenewAlliance::RenewAlliance(GameCore::Diplomacy::Action::Types::Type eType) {
    /* XP2 assembly
    0x290e450: push   rbx
    0x290e451: mov    rbx,rdi
    0x290e454: call   1f061d0 <GameCore::Diplomacy::Action::Instance::Instance(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290e459: mov    rax,QWORD PTR [rip+0x12109c8]        # 3b1ee28 <vtable for GameCore::Diplomacy::Action::RenewAlliance+0x5b078>
    0x290e460: add    rax,0x10
    0x290e464: mov    QWORD PTR [rbx],rax
    0x290e467: mov    BYTE PTR [rbx+0x28],0x0
    0x290e46b: pop    rbx
    0x290e46c: ret
    */
    xp2::unimplemented(0x290e450);
}

// XP2 pending 0x290e470
void RenewAlliance::ToVariants(xp2::Type<"Data::TypedVariantMap"> & kMap) const {
    /* XP2 assembly
    0x290e470: push   r14
    0x290e472: push   rbx
    0x290e473: push   rax
    0x290e474: mov    rbx,rsi
    0x290e477: mov    r14,rdi
    0x290e47a: call   1e718b0 <GameCore::Diplomacy::Action::Instance::ToVariants(Data::TypedVariantMap&) const@plt>
    0x290e47f: mov    rax,QWORD PTR [rbx]
    0x290e482: mov    rax,QWORD PTR [rax+0x88]
    0x290e489: movzx  edx,BYTE PTR [r14+0x28]
    0x290e48e: mov    esi,0xa653b30
    0x290e493: mov    rdi,rbx
    0x290e496: add    rsp,0x8
    0x290e49a: pop    rbx
    0x290e49b: pop    r14
    0x290e49d: jmp    rax
    */
    xp2::unimplemented(0x290e470);
}

// XP2 pending 0x290e4a0
void RenewAlliance::FromVariants(const xp2::Type<"Data::TypedVariantMap"> & kMap) {
    /* XP2 assembly
    0x290e4a0: push   r14
    0x290e4a2: push   rbx
    0x290e4a3: push   rax
    0x290e4a4: mov    rbx,rsi
    0x290e4a7: mov    r14,rdi
    0x290e4aa: call   1e02290 <GameCore::Diplomacy::Action::Instance::FromVariants(Data::TypedVariantMap const&)@plt>
    0x290e4af: mov    rax,QWORD PTR [rbx]
    0x290e4b2: mov    esi,0xa653b30
    0x290e4b7: mov    rdi,rbx
    0x290e4ba: call   QWORD PTR [rax+0x60]
    0x290e4bd: test   rax,rax
    0x290e4c0: je     290e4ce
    0x290e4c2: mov    rdi,rax
    0x290e4c5: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x290e4ca: mov    BYTE PTR [r14+0x28],al
    0x290e4ce: add    rsp,0x8
    0x290e4d2: pop    rbx
    0x290e4d3: pop    r14
    0x290e4d5: ret
    */
    xp2::unimplemented(0x290e4a0);
}

// XP2 pending 0x290e770
GameCore::Diplomacy::Action::Instance * RenewAlliance::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    /* XP2 assembly
    0x290e770: push   rbp
    0x290e771: push   r14
    0x290e773: push   rbx
    0x290e774: mov    ebp,edi
    0x290e776: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x290e77b: mov    r14d,eax
    0x290e77e: lea    rdx,[rip+0x620ab1]        # 2f2f236 <typeinfo name for GameCore::Diplomacy::Action::Instance+0x26>
    0x290e785: mov    edi,0x30
    0x290e78a: mov    ecx,0x80
    0x290e78f: mov    r8d,0x33
    0x290e795: xor    r9d,r9d
    0x290e798: mov    esi,r14d
    0x290e79b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x290e7a0: mov    rbx,rax
    0x290e7a3: mov    rdi,rbx
    0x290e7a6: mov    esi,ebp
    0x290e7a8: call   1f766c0 <GameCore::Diplomacy::Action::RenewAlliance::RenewAlliance(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290e7ad: mov    rax,rbx
    0x290e7b0: pop    rbx
    0x290e7b1: pop    r14
    0x290e7b3: pop    rbp
    0x290e7b4: ret
    0x290e7b5: mov    rbp,rax
    0x290e7b8: lea    rdx,[rip+0x620a77]        # 2f2f236 <typeinfo name for GameCore::Diplomacy::Action::Instance+0x26>
    0x290e7bf: mov    ecx,0x80
    0x290e7c4: mov    r8d,0x33
    0x290e7ca: xor    r9d,r9d
    0x290e7cd: mov    rdi,rbx
    0x290e7d0: mov    esi,r14d
    0x290e7d3: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x290e7d8: mov    rdi,rbp
    0x290e7db: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x290e770);
}

// XP2 pending 0x290e8e0
RenewAlliance::~RenewAlliance() {
    /* XP2 assembly
    0x290e8e0: push   rbx
    0x290e8e1: mov    rbx,rdi
    0x290e8e4: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x290e8e9: mov    rdi,rbx
    0x290e8ec: pop    rbx
    0x290e8ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x290e8e0);
}

} // namespace xp2::GameCore::Diplomacy::Action
