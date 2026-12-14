#include "xp2/GameCore/Definition/BarbarianTribe_MapConditionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ea950
GameCore::Definition::BarbarianTribe_MapCondition * BarbarianTribe_MapConditionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ea950: push   r14
    0x21ea952: push   rbx
    0x21ea953: push   rax
    0x21ea954: mov    rbx,rdi
    0x21ea957: mov    edi,0x78
    0x21ea95c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ea961: mov    r14,rax
    0x21ea964: xorps  xmm0,xmm0
    0x21ea967: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21ea96c: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21ea971: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21ea976: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21ea97b: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21ea980: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21ea985: movaps XMMWORD PTR [r14],xmm0
    0x21ea989: mov    QWORD PTR [r14+0x70],0x0
    0x21ea991: mov    rdi,r14
    0x21ea994: call   1ec8780 <GameCore::Definition::BarbarianTribe_MapCondition::BarbarianTribe_MapCondition()@plt>
    0x21ea999: mov    rax,QWORD PTR [rbx]
    0x21ea99c: xor    esi,esi
    0x21ea99e: mov    rdi,rbx
    0x21ea9a1: call   QWORD PTR [rax+0xf8]
    0x21ea9a7: mov    rdi,r14
    0x21ea9aa: mov    esi,eax
    0x21ea9ac: call   1f0a170 <GameCore::Definition::BarbarianTribe_MapCondition::SetDatabaseRowId(int)@plt>
    0x21ea9b1: mov    rax,QWORD PTR [rbx]
    0x21ea9b4: mov    esi,0x1
    0x21ea9b9: mov    rdi,rbx
    0x21ea9bc: call   QWORD PTR [rax+0xd0]
    0x21ea9c2: cmp    eax,0x5
    0x21ea9c5: jne    21ea9ce
    0x21ea9c7: xor    esi,esi
    0x21ea9c9: mov    rdi,r14
    0x21ea9cc: jmp    21ea9e5
    0x21ea9ce: mov    rax,QWORD PTR [rbx]
    0x21ea9d1: mov    esi,0x1
    0x21ea9d6: mov    rdi,rbx
    0x21ea9d9: call   QWORD PTR [rax+0xe8]
    0x21ea9df: mov    rdi,r14
    0x21ea9e2: mov    rsi,rax
    0x21ea9e5: call   1eb76f0 <GameCore::Definition::BarbarianTribe_MapCondition::SetFeatureType(char const*)@plt>
    0x21ea9ea: mov    rax,QWORD PTR [rbx]
    0x21ea9ed: mov    esi,0x2
    0x21ea9f2: mov    rdi,rbx
    0x21ea9f5: call   QWORD PTR [rax+0xf0]
    0x21ea9fb: movzx  esi,al
    0x21ea9fe: mov    rdi,r14
    0x21eaa01: call   1f2c550 <GameCore::Definition::BarbarianTribe_MapCondition::SetIsInvert(bool)@plt>
    0x21eaa06: mov    rax,QWORD PTR [rbx]
    0x21eaa09: mov    esi,0x3
    0x21eaa0e: mov    rdi,rbx
    0x21eaa11: call   QWORD PTR [rax+0xe8]
    0x21eaa17: mov    rdi,r14
    0x21eaa1a: mov    rsi,rax
    0x21eaa1d: call   1f68a00 <GameCore::Definition::BarbarianTribe_MapCondition::SetMapConditionSetType(char const*)@plt>
    0x21eaa22: mov    rax,QWORD PTR [rbx]
    0x21eaa25: mov    esi,0x4
    0x21eaa2a: mov    rdi,rbx
    0x21eaa2d: call   QWORD PTR [rax+0xf8]
    0x21eaa33: mov    rdi,r14
    0x21eaa36: mov    esi,eax
    0x21eaa38: call   1f94930 <GameCore::Definition::BarbarianTribe_MapCondition::SetRange(int)@plt>
    0x21eaa3d: mov    rax,QWORD PTR [rbx]
    0x21eaa40: mov    esi,0x5
    0x21eaa45: mov    rdi,rbx
    0x21eaa48: call   QWORD PTR [rax+0xd0]
    0x21eaa4e: cmp    eax,0x5
    0x21eaa51: jne    21eaa5a
    0x21eaa53: xor    esi,esi
    0x21eaa55: mov    rdi,r14
    0x21eaa58: jmp    21eaa71
    0x21eaa5a: mov    rax,QWORD PTR [rbx]
    0x21eaa5d: mov    esi,0x5
    0x21eaa62: mov    rdi,rbx
    0x21eaa65: call   QWORD PTR [rax+0xe8]
    0x21eaa6b: mov    rdi,r14
    0x21eaa6e: mov    rsi,rax
    0x21eaa71: call   1e5d540 <GameCore::Definition::BarbarianTribe_MapCondition::SetResourceType(char const*)@plt>
    0x21eaa76: mov    rax,QWORD PTR [rbx]
    0x21eaa79: mov    esi,0x6
    0x21eaa7e: mov    rdi,rbx
    0x21eaa81: call   QWORD PTR [rax+0xd0]
    0x21eaa87: cmp    eax,0x5
    0x21eaa8a: jne    21eaa93
    0x21eaa8c: xor    esi,esi
    0x21eaa8e: mov    rdi,r14
    0x21eaa91: jmp    21eaaaa
    0x21eaa93: mov    rax,QWORD PTR [rbx]
    0x21eaa96: mov    esi,0x6
    0x21eaa9b: mov    rdi,rbx
    0x21eaa9e: call   QWORD PTR [rax+0xe8]
    0x21eaaa4: mov    rdi,r14
    0x21eaaa7: mov    rsi,rax
    0x21eaaaa: call   1e00c40 <GameCore::Definition::BarbarianTribe_MapCondition::SetTerrainType(char const*)@plt>
    0x21eaaaf: mov    rax,r14
    0x21eaab2: add    rsp,0x8
    0x21eaab6: pop    rbx
    0x21eaab7: pop    r14
    0x21eaab9: ret
    0x21eaaba: mov    rbx,rax
    0x21eaabd: mov    rdi,r14
    0x21eaac0: call   1e79f60 <operator delete(void*)@plt>
    0x21eaac5: mov    rdi,rbx
    0x21eaac8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ea950);
}

// XP2 pending 0x21eaad0
const char * BarbarianTribe_MapConditionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eaad0: lea    rax,[rip+0xc4bf31]        # 2e36a08 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xde8>
    0x21eaad7: ret
    */
    xp2::unimplemented(0x21eaad0);
}

// XP2 pending 0x21eaae0
const char * BarbarianTribe_MapConditionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eaae0: lea    rax,[rip+0xc4bf53]        # 2e36a3a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe1a>
    0x21eaae7: ret
    */
    xp2::unimplemented(0x21eaae0);
}

} // namespace xp2::GameCore::Definition
