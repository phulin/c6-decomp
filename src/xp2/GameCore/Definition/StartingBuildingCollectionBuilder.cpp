#include "xp2/GameCore/Definition/StartingBuildingCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2218840
GameCore::Definition::StartingBuilding * StartingBuildingCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2218840: push   r14
    0x2218842: push   rbx
    0x2218843: push   rax
    0x2218844: mov    r14,rdi
    0x2218847: mov    edi,0x70
    0x221884c: call   1e72570 <operator new(unsigned long)@plt>
    0x2218851: mov    rbx,rax
    0x2218854: xorps  xmm0,xmm0
    0x2218857: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x221885b: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x221885f: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x2218863: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2218867: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221886b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221886f: movaps XMMWORD PTR [rbx],xmm0
    0x2218872: mov    rdi,rbx
    0x2218875: call   1ed5b80 <GameCore::Definition::StartingBuilding::StartingBuilding()@plt>
    0x221887a: mov    rax,QWORD PTR [r14]
    0x221887d: xor    esi,esi
    0x221887f: mov    rdi,r14
    0x2218882: call   QWORD PTR [rax+0xf8]
    0x2218888: mov    rdi,rbx
    0x221888b: mov    esi,eax
    0x221888d: call   1f42180 <GameCore::Definition::StartingBuilding::SetDatabaseRowId(int)@plt>
    0x2218892: mov    rax,QWORD PTR [r14]
    0x2218895: mov    esi,0x1
    0x221889a: mov    rdi,r14
    0x221889d: call   QWORD PTR [rax+0xe8]
    0x22188a3: mov    rdi,rbx
    0x22188a6: mov    rsi,rax
    0x22188a9: call   1fadb80 <GameCore::Definition::StartingBuilding::SetBuilding(char const*)@plt>
    0x22188ae: mov    rax,QWORD PTR [r14]
    0x22188b1: mov    esi,0x2
    0x22188b6: mov    rdi,r14
    0x22188b9: call   QWORD PTR [rax+0xd0]
    0x22188bf: cmp    eax,0x5
    0x22188c2: jne    22188cb
    0x22188c4: xor    esi,esi
    0x22188c6: mov    rdi,rbx
    0x22188c9: jmp    22188e2
    0x22188cb: mov    rax,QWORD PTR [r14]
    0x22188ce: mov    esi,0x2
    0x22188d3: mov    rdi,r14
    0x22188d6: call   QWORD PTR [rax+0xe8]
    0x22188dc: mov    rdi,rbx
    0x22188df: mov    rsi,rax
    0x22188e2: call   1f8c0c0 <GameCore::Definition::StartingBuilding::SetDistrict(char const*)@plt>
    0x22188e7: mov    rax,QWORD PTR [r14]
    0x22188ea: mov    esi,0x3
    0x22188ef: mov    rdi,r14
    0x22188f2: call   QWORD PTR [rax+0xe8]
    0x22188f8: mov    rdi,rbx
    0x22188fb: mov    rsi,rax
    0x22188fe: call   1f0f340 <GameCore::Definition::StartingBuilding::SetEra(char const*)@plt>
    0x2218903: mov    rax,QWORD PTR [r14]
    0x2218906: mov    esi,0x4
    0x221890b: mov    rdi,r14
    0x221890e: call   QWORD PTR [rax+0xd0]
    0x2218914: cmp    eax,0x5
    0x2218917: jne    2218920
    0x2218919: xor    esi,esi
    0x221891b: mov    rdi,rbx
    0x221891e: jmp    2218937
    0x2218920: mov    rax,QWORD PTR [r14]
    0x2218923: mov    esi,0x4
    0x2218928: mov    rdi,r14
    0x221892b: call   QWORD PTR [rax+0xe8]
    0x2218931: mov    rdi,rbx
    0x2218934: mov    rsi,rax
    0x2218937: call   1f5d3a0 <GameCore::Definition::StartingBuilding::SetMinDifficulty(char const*)@plt>
    0x221893c: mov    rax,QWORD PTR [r14]
    0x221893f: mov    esi,0x5
    0x2218944: mov    rdi,r14
    0x2218947: call   QWORD PTR [rax+0xf0]
    0x221894d: movzx  esi,al
    0x2218950: mov    rdi,rbx
    0x2218953: call   1f7b670 <GameCore::Definition::StartingBuilding::SetIsMinorOnly(bool)@plt>
    0x2218958: mov    rax,rbx
    0x221895b: add    rsp,0x8
    0x221895f: pop    rbx
    0x2218960: pop    r14
    0x2218962: ret
    0x2218963: mov    r14,rax
    0x2218966: mov    rdi,rbx
    0x2218969: call   1e79f60 <operator delete(void*)@plt>
    0x221896e: mov    rdi,r14
    0x2218971: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2218840);
}

// XP2 pending 0x2218980
const char * StartingBuildingCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2218980: lea    rax,[rip+0xc29247]        # 2e41bce <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbfae>
    0x2218987: ret
    */
    xp2::unimplemented(0x2218980);
}

// XP2 pending 0x2218990
const char * StartingBuildingCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2218990: lea    rax,[rip+0xc2925e]        # 2e41bf5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbfd5>
    0x2218997: ret
    */
    xp2::unimplemented(0x2218990);
}

} // namespace xp2::GameCore::Definition
