#include "xp2/GameCore/Definition/BuildingReplaceCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ed980
GameCore::Definition::BuildingReplace * BuildingReplaceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ed980: push   r14
    0x21ed982: push   rbx
    0x21ed983: push   rax
    0x21ed984: mov    r14,rdi
    0x21ed987: mov    edi,0x40
    0x21ed98c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ed991: mov    rbx,rax
    0x21ed994: xorps  xmm0,xmm0
    0x21ed997: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21ed99b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ed99f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ed9a3: movaps XMMWORD PTR [rbx],xmm0
    0x21ed9a6: mov    rdi,rbx
    0x21ed9a9: call   1e93070 <GameCore::Definition::BuildingReplace::BuildingReplace()@plt>
    0x21ed9ae: mov    rax,QWORD PTR [r14]
    0x21ed9b1: xor    esi,esi
    0x21ed9b3: mov    rdi,r14
    0x21ed9b6: call   QWORD PTR [rax+0xf8]
    0x21ed9bc: mov    rdi,rbx
    0x21ed9bf: mov    esi,eax
    0x21ed9c1: call   1e39fa0 <GameCore::Definition::BuildingReplace::SetDatabaseRowId(int)@plt>
    0x21ed9c6: mov    rax,QWORD PTR [r14]
    0x21ed9c9: mov    esi,0x1
    0x21ed9ce: mov    rdi,r14
    0x21ed9d1: call   QWORD PTR [rax+0xe8]
    0x21ed9d7: mov    rdi,rbx
    0x21ed9da: mov    rsi,rax
    0x21ed9dd: call   1efb410 <GameCore::Definition::BuildingReplace::SetCivUniqueBuildingType(char const*)@plt>
    0x21ed9e2: mov    rax,QWORD PTR [r14]
    0x21ed9e5: mov    esi,0x2
    0x21ed9ea: mov    rdi,r14
    0x21ed9ed: call   QWORD PTR [rax+0xe8]
    0x21ed9f3: mov    rdi,rbx
    0x21ed9f6: mov    rsi,rax
    0x21ed9f9: call   1f4e760 <GameCore::Definition::BuildingReplace::SetReplacesBuildingType(char const*)@plt>
    0x21ed9fe: mov    rax,rbx
    0x21eda01: add    rsp,0x8
    0x21eda05: pop    rbx
    0x21eda06: pop    r14
    0x21eda08: ret
    0x21eda09: mov    r14,rax
    0x21eda0c: mov    rdi,rbx
    0x21eda0f: call   1e79f60 <operator delete(void*)@plt>
    0x21eda14: mov    rdi,r14
    0x21eda17: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ed980);
}

// XP2 pending 0x21eda20
const char * BuildingReplaceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eda20: lea    rax,[rip+0xc49a91]        # 2e374b8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1898>
    0x21eda27: ret
    */
    xp2::unimplemented(0x21eda20);
}

// XP2 pending 0x21eda30
const char * BuildingReplaceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eda30: lea    rax,[rip+0xc49aa7]        # 2e374de <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18be>
    0x21eda37: ret
    */
    xp2::unimplemented(0x21eda30);
}

} // namespace xp2::GameCore::Definition
