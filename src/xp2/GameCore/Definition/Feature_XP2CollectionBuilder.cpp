#include "xp2/GameCore/Definition/Feature_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f96d0
GameCore::Definition::Feature_XP2 * Feature_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f96d0: push   r14
    0x21f96d2: push   rbx
    0x21f96d3: push   rax
    0x21f96d4: mov    rbx,rdi
    0x21f96d7: mov    edi,0x30
    0x21f96dc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f96e1: mov    r14,rax
    0x21f96e4: xorps  xmm0,xmm0
    0x21f96e7: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f96ec: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f96f1: movaps XMMWORD PTR [r14],xmm0
    0x21f96f5: mov    rdi,r14
    0x21f96f8: call   1f50460 <GameCore::Definition::Feature_XP2::Feature_XP2()@plt>
    0x21f96fd: mov    rax,QWORD PTR [rbx]
    0x21f9700: xor    esi,esi
    0x21f9702: mov    rdi,rbx
    0x21f9705: call   QWORD PTR [rax+0xf8]
    0x21f970b: mov    rdi,r14
    0x21f970e: mov    esi,eax
    0x21f9710: call   1e2d320 <GameCore::Definition::Feature_XP2::SetDatabaseRowId(int)@plt>
    0x21f9715: mov    rax,QWORD PTR [rbx]
    0x21f9718: mov    esi,0x1
    0x21f971d: mov    rdi,rbx
    0x21f9720: call   QWORD PTR [rax+0xf0]
    0x21f9726: movzx  esi,al
    0x21f9729: mov    rdi,r14
    0x21f972c: call   1f5afb0 <GameCore::Definition::Feature_XP2::SetIsEruptable(bool)@plt>
    0x21f9731: mov    rax,QWORD PTR [rbx]
    0x21f9734: mov    esi,0x2
    0x21f9739: mov    rdi,rbx
    0x21f973c: call   QWORD PTR [rax+0xe8]
    0x21f9742: mov    rdi,r14
    0x21f9745: mov    rsi,rax
    0x21f9748: call   1e7f2c0 <GameCore::Definition::Feature_XP2::SetFeatureType(char const*)@plt>
    0x21f974d: mov    rax,QWORD PTR [rbx]
    0x21f9750: mov    esi,0x3
    0x21f9755: mov    rdi,rbx
    0x21f9758: call   QWORD PTR [rax+0xf0]
    0x21f975e: movzx  esi,al
    0x21f9761: mov    rdi,r14
    0x21f9764: call   1f72890 <GameCore::Definition::Feature_XP2::SetIsValidDistrictPlacement(bool)@plt>
    0x21f9769: mov    rax,QWORD PTR [rbx]
    0x21f976c: mov    esi,0x4
    0x21f9771: mov    rdi,rbx
    0x21f9774: call   QWORD PTR [rax+0xf0]
    0x21f977a: movzx  esi,al
    0x21f977d: mov    rdi,r14
    0x21f9780: call   1e6f6e0 <GameCore::Definition::Feature_XP2::SetIsValidForReplacement(bool)@plt>
    0x21f9785: mov    rax,QWORD PTR [rbx]
    0x21f9788: mov    esi,0x5
    0x21f978d: mov    rdi,rbx
    0x21f9790: call   QWORD PTR [rax+0xf0]
    0x21f9796: movzx  esi,al
    0x21f9799: mov    rdi,r14
    0x21f979c: call   1f61770 <GameCore::Definition::Feature_XP2::SetIsValidWonderPlacement(bool)@plt>
    0x21f97a1: mov    rax,QWORD PTR [rbx]
    0x21f97a4: mov    esi,0x6
    0x21f97a9: mov    rdi,rbx
    0x21f97ac: call   QWORD PTR [rax+0xf0]
    0x21f97b2: movzx  esi,al
    0x21f97b5: mov    rdi,r14
    0x21f97b8: call   1eaa370 <GameCore::Definition::Feature_XP2::SetIsVolcano(bool)@plt>
    0x21f97bd: mov    rax,r14
    0x21f97c0: add    rsp,0x8
    0x21f97c4: pop    rbx
    0x21f97c5: pop    r14
    0x21f97c7: ret
    0x21f97c8: mov    rbx,rax
    0x21f97cb: mov    rdi,r14
    0x21f97ce: call   1e79f60 <operator delete(void*)@plt>
    0x21f97d3: mov    rdi,rbx
    0x21f97d6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f96d0);
}

// XP2 pending 0x21f97e0
const char * Feature_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f97e0: lea    rax,[rip+0xc417ee]        # 2e3afd5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x53b5>
    0x21f97e7: ret
    */
    xp2::unimplemented(0x21f97e0);
}

// XP2 pending 0x21f97f0
const char * Feature_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f97f0: lea    rax,[rip+0xc41800]        # 2e3aff7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x53d7>
    0x21f97f7: ret
    */
    xp2::unimplemented(0x21f97f0);
}

} // namespace xp2::GameCore::Definition
