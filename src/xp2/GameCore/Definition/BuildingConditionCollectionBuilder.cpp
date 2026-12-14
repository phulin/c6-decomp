#include "xp2/GameCore/Definition/BuildingConditionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ed730
GameCore::Definition::BuildingCondition * BuildingConditionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ed730: push   r14
    0x21ed732: push   rbx
    0x21ed733: push   rax
    0x21ed734: mov    r14,rdi
    0x21ed737: mov    edi,0x38
    0x21ed73c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ed741: mov    rbx,rax
    0x21ed744: xorps  xmm0,xmm0
    0x21ed747: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ed74b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ed74f: movaps XMMWORD PTR [rbx],xmm0
    0x21ed752: mov    QWORD PTR [rbx+0x30],0x0
    0x21ed75a: mov    rdi,rbx
    0x21ed75d: call   1ef9700 <GameCore::Definition::BuildingCondition::BuildingCondition()@plt>
    0x21ed762: mov    rax,QWORD PTR [r14]
    0x21ed765: xor    esi,esi
    0x21ed767: mov    rdi,r14
    0x21ed76a: call   QWORD PTR [rax+0xf8]
    0x21ed770: mov    rdi,rbx
    0x21ed773: mov    esi,eax
    0x21ed775: call   1f1c290 <GameCore::Definition::BuildingCondition::SetDatabaseRowId(int)@plt>
    0x21ed77a: mov    rax,QWORD PTR [r14]
    0x21ed77d: mov    esi,0x1
    0x21ed782: mov    rdi,r14
    0x21ed785: call   QWORD PTR [rax+0xe8]
    0x21ed78b: mov    rdi,rbx
    0x21ed78e: mov    rsi,rax
    0x21ed791: call   1e23a00 <GameCore::Definition::BuildingCondition::SetBuildingType(char const*)@plt>
    0x21ed796: mov    rax,QWORD PTR [r14]
    0x21ed799: mov    esi,0x2
    0x21ed79e: mov    rdi,r14
    0x21ed7a1: call   QWORD PTR [rax+0xf0]
    0x21ed7a7: movzx  esi,al
    0x21ed7aa: mov    rdi,rbx
    0x21ed7ad: call   1ec9ff0 <GameCore::Definition::BuildingCondition::SetIsUnlocksFromEffect(bool)@plt>
    0x21ed7b2: mov    rax,rbx
    0x21ed7b5: add    rsp,0x8
    0x21ed7b9: pop    rbx
    0x21ed7ba: pop    r14
    0x21ed7bc: ret
    0x21ed7bd: mov    r14,rax
    0x21ed7c0: mov    rdi,rbx
    0x21ed7c3: call   1e79f60 <operator delete(void*)@plt>
    0x21ed7c8: mov    rdi,r14
    0x21ed7cb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ed730);
}

// XP2 pending 0x21ed7d0
const char * BuildingConditionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ed7d0: lea    rax,[rip+0xc49bf4]        # 2e373cb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17ab>
    0x21ed7d7: ret
    */
    xp2::unimplemented(0x21ed7d0);
}

// XP2 pending 0x21ed7e0
const char * BuildingConditionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ed7e0: lea    rax,[rip+0xc49c0c]        # 2e373f3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17d3>
    0x21ed7e7: ret
    */
    xp2::unimplemented(0x21ed7e0);
}

} // namespace xp2::GameCore::Definition
