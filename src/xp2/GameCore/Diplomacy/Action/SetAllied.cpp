#include "xp2/GameCore/Diplomacy/Action/SetAllied.hpp"

namespace xp2::GameCore::Diplomacy::Action {

// XP2 pending 0x290e900
SetAllied::SetAllied(GameCore::Diplomacy::Action::Types::Type eType) {
    /* XP2 assembly
    0x290e900: push   rbx
    0x290e901: mov    rbx,rdi
    0x290e904: call   1f061d0 <GameCore::Diplomacy::Action::Instance::Instance(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290e909: mov    rax,QWORD PTR [rip+0x11ffde8]        # 3b0e6f8 <vtable for GameCore::Diplomacy::Action::SetAllied+0x4a8d8>
    0x290e910: add    rax,0x10
    0x290e914: mov    QWORD PTR [rbx],rax
    0x290e917: mov    BYTE PTR [rbx+0x28],0x0
    0x290e91b: pop    rbx
    0x290e91c: ret
    */
    xp2::unimplemented(0x290e900);
}

// XP2 pending 0x290e920
void SetAllied::ToVariants(xp2::Type<"Data::TypedVariantMap"> & kMap) const {
    /* XP2 assembly
    0x290e920: push   r14
    0x290e922: push   rbx
    0x290e923: push   rax
    0x290e924: mov    rbx,rsi
    0x290e927: mov    r14,rdi
    0x290e92a: call   1e718b0 <GameCore::Diplomacy::Action::Instance::ToVariants(Data::TypedVariantMap&) const@plt>
    0x290e92f: mov    rax,QWORD PTR [rbx]
    0x290e932: mov    rax,QWORD PTR [rax+0x88]
    0x290e939: movzx  edx,BYTE PTR [r14+0x28]
    0x290e93e: mov    esi,0xa653b30
    0x290e943: mov    rdi,rbx
    0x290e946: add    rsp,0x8
    0x290e94a: pop    rbx
    0x290e94b: pop    r14
    0x290e94d: jmp    rax
    */
    xp2::unimplemented(0x290e920);
}

// XP2 pending 0x290e950
void SetAllied::FromVariants(const xp2::Type<"Data::TypedVariantMap"> & kMap) {
    /* XP2 assembly
    0x290e950: push   r14
    0x290e952: push   rbx
    0x290e953: push   rax
    0x290e954: mov    rbx,rsi
    0x290e957: mov    r14,rdi
    0x290e95a: call   1e02290 <GameCore::Diplomacy::Action::Instance::FromVariants(Data::TypedVariantMap const&)@plt>
    0x290e95f: mov    rax,QWORD PTR [rbx]
    0x290e962: mov    esi,0xa653b30
    0x290e967: mov    rdi,rbx
    0x290e96a: call   QWORD PTR [rax+0x60]
    0x290e96d: test   rax,rax
    0x290e970: je     290e97e
    0x290e972: mov    rdi,rax
    0x290e975: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x290e97a: mov    BYTE PTR [r14+0x28],al
    0x290e97e: add    rsp,0x8
    0x290e982: pop    rbx
    0x290e983: pop    r14
    0x290e985: ret
    */
    xp2::unimplemented(0x290e950);
}

// XP2 pending 0x290e9b0
GameCore::Diplomacy::Action::Instance * SetAllied::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    /* XP2 assembly
    0x290e9b0: push   rbp
    0x290e9b1: push   r14
    0x290e9b3: push   rbx
    0x290e9b4: mov    ebp,edi
    0x290e9b6: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x290e9bb: mov    r14d,eax
    0x290e9be: lea    rdx,[rip+0x6208f7]        # 2f2f2bc <typeinfo name for GameCore::Diplomacy::Action::RenewAlliance+0x2c>
    0x290e9c5: mov    edi,0x30
    0x290e9ca: mov    ecx,0x63
    0x290e9cf: mov    r8d,0x33
    0x290e9d5: xor    r9d,r9d
    0x290e9d8: mov    esi,r14d
    0x290e9db: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x290e9e0: mov    rbx,rax
    0x290e9e3: mov    rdi,rbx
    0x290e9e6: mov    esi,ebp
    0x290e9e8: call   1f3ba90 <GameCore::Diplomacy::Action::SetAllied::SetAllied(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290e9ed: mov    rax,rbx
    0x290e9f0: pop    rbx
    0x290e9f1: pop    r14
    0x290e9f3: pop    rbp
    0x290e9f4: ret
    0x290e9f5: mov    rbp,rax
    0x290e9f8: lea    rdx,[rip+0x6208bd]        # 2f2f2bc <typeinfo name for GameCore::Diplomacy::Action::RenewAlliance+0x2c>
    0x290e9ff: mov    ecx,0x63
    0x290ea04: mov    r8d,0x33
    0x290ea0a: xor    r9d,r9d
    0x290ea0d: mov    rdi,rbx
    0x290ea10: mov    esi,r14d
    0x290ea13: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x290ea18: mov    rdi,rbp
    0x290ea1b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x290e9b0);
}

// XP2 pending 0x290eae0
SetAllied::~SetAllied() {
    /* XP2 assembly
    0x290eae0: push   rbx
    0x290eae1: mov    rbx,rdi
    0x290eae4: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x290eae9: mov    rdi,rbx
    0x290eaec: pop    rbx
    0x290eaed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x290eae0);
}

} // namespace xp2::GameCore::Diplomacy::Action
