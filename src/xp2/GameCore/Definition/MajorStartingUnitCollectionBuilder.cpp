#include "xp2/GameCore/Definition/MajorStartingUnitCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2201c70
GameCore::Definition::MajorStartingUnit * MajorStartingUnitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2201c70: push   r14
    0x2201c72: push   rbx
    0x2201c73: push   rax
    0x2201c74: mov    rbx,rdi
    0x2201c77: mov    edi,0x70
    0x2201c7c: call   1e72570 <operator new(unsigned long)@plt>
    0x2201c81: mov    r14,rax
    0x2201c84: xorps  xmm0,xmm0
    0x2201c87: movaps XMMWORD PTR [r14+0x60],xmm0
    0x2201c8c: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2201c91: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2201c96: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2201c9b: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2201ca0: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2201ca5: movaps XMMWORD PTR [r14],xmm0
    0x2201ca9: mov    rdi,r14
    0x2201cac: call   1e6b5b0 <GameCore::Definition::MajorStartingUnit::MajorStartingUnit()@plt>
    0x2201cb1: mov    rax,QWORD PTR [rbx]
    0x2201cb4: xor    esi,esi
    0x2201cb6: mov    rdi,rbx
    0x2201cb9: call   QWORD PTR [rax+0xf8]
    0x2201cbf: mov    rdi,r14
    0x2201cc2: mov    esi,eax
    0x2201cc4: call   1e77790 <GameCore::Definition::MajorStartingUnit::SetDatabaseRowId(int)@plt>
    0x2201cc9: mov    rax,QWORD PTR [rbx]
    0x2201ccc: mov    esi,0x1
    0x2201cd1: mov    rdi,rbx
    0x2201cd4: call   QWORD PTR [rax+0xf0]
    0x2201cda: movzx  esi,al
    0x2201cdd: mov    rdi,r14
    0x2201ce0: call   1f820a0 <GameCore::Definition::MajorStartingUnit::SetIsAiOnly(bool)@plt>
    0x2201ce5: mov    rax,QWORD PTR [rbx]
    0x2201ce8: mov    esi,0x2
    0x2201ced: mov    rdi,rbx
    0x2201cf0: call   QWORD PTR [rax+0x118]
    0x2201cf6: mov    rdi,r14
    0x2201cf9: call   1eed400 <GameCore::Definition::MajorStartingUnit::SetDifficultyDelta(float)@plt>
    0x2201cfe: mov    rax,QWORD PTR [rbx]
    0x2201d01: mov    esi,0x3
    0x2201d06: mov    rdi,rbx
    0x2201d09: call   QWORD PTR [rax+0xe8]
    0x2201d0f: mov    rdi,r14
    0x2201d12: mov    rsi,rax
    0x2201d15: call   1f6ebf0 <GameCore::Definition::MajorStartingUnit::SetDistrict(char const*)@plt>
    0x2201d1a: mov    rax,QWORD PTR [rbx]
    0x2201d1d: mov    esi,0x4
    0x2201d22: mov    rdi,rbx
    0x2201d25: call   QWORD PTR [rax+0xe8]
    0x2201d2b: mov    rdi,r14
    0x2201d2e: mov    rsi,rax
    0x2201d31: call   1e70190 <GameCore::Definition::MajorStartingUnit::SetEra(char const*)@plt>
    0x2201d36: mov    rax,QWORD PTR [rbx]
    0x2201d39: mov    esi,0x5
    0x2201d3e: mov    rdi,rbx
    0x2201d41: call   QWORD PTR [rax+0xd0]
    0x2201d47: cmp    eax,0x5
    0x2201d4a: jne    2201d53
    0x2201d4c: xor    esi,esi
    0x2201d4e: mov    rdi,r14
    0x2201d51: jmp    2201d6a
    0x2201d53: mov    rax,QWORD PTR [rbx]
    0x2201d56: mov    esi,0x5
    0x2201d5b: mov    rdi,rbx
    0x2201d5e: call   QWORD PTR [rax+0xe8]
    0x2201d64: mov    rdi,r14
    0x2201d67: mov    rsi,rax
    0x2201d6a: call   1ed4fd0 <GameCore::Definition::MajorStartingUnit::SetMinDifficulty(char const*)@plt>
    0x2201d6f: mov    rax,QWORD PTR [rbx]
    0x2201d72: mov    esi,0x6
    0x2201d77: mov    rdi,rbx
    0x2201d7a: call   QWORD PTR [rax+0xf0]
    0x2201d80: movzx  esi,al
    0x2201d83: mov    rdi,r14
    0x2201d86: call   1ed3ca0 <GameCore::Definition::MajorStartingUnit::SetIsNotStartTile(bool)@plt>
    0x2201d8b: mov    rax,QWORD PTR [rbx]
    0x2201d8e: mov    esi,0x7
    0x2201d93: mov    rdi,rbx
    0x2201d96: call   QWORD PTR [rax+0xf0]
    0x2201d9c: movzx  esi,al
    0x2201d9f: mov    rdi,r14
    0x2201da2: call   1ed8520 <GameCore::Definition::MajorStartingUnit::SetIsOnDistrictCreated(bool)@plt>
    0x2201da7: mov    rax,QWORD PTR [rbx]
    0x2201daa: mov    esi,0x8
    0x2201daf: mov    rdi,rbx
    0x2201db2: call   QWORD PTR [rax+0xf8]
    0x2201db8: mov    rdi,r14
    0x2201dbb: mov    esi,eax
    0x2201dbd: call   1ef8470 <GameCore::Definition::MajorStartingUnit::SetQuantity(int)@plt>
    0x2201dc2: mov    rax,QWORD PTR [rbx]
    0x2201dc5: mov    esi,0x9
    0x2201dca: mov    rdi,rbx
    0x2201dcd: call   QWORD PTR [rax+0xe8]
    0x2201dd3: mov    rdi,r14
    0x2201dd6: mov    rsi,rax
    0x2201dd9: call   1f8e730 <GameCore::Definition::MajorStartingUnit::SetUnit(char const*)@plt>
    0x2201dde: mov    rax,r14
    0x2201de1: add    rsp,0x8
    0x2201de5: pop    rbx
    0x2201de6: pop    r14
    0x2201de8: ret
    0x2201de9: mov    rbx,rax
    0x2201dec: mov    rdi,r14
    0x2201def: call   1e79f60 <operator delete(void*)@plt>
    0x2201df4: mov    rdi,rbx
    0x2201df7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2201c70);
}

// XP2 pending 0x2201e00
const char * MajorStartingUnitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2201e00: lea    rax,[rip+0xc3bdd6]        # 2e3dbdd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7fbd>
    0x2201e07: ret
    */
    xp2::unimplemented(0x2201e00);
}

// XP2 pending 0x2201e10
const char * MajorStartingUnitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2201e10: lea    rax,[rip+0xc3bdee]        # 2e3dc05 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7fe5>
    0x2201e17: ret
    */
    xp2::unimplemented(0x2201e10);
}

} // namespace xp2::GameCore::Definition
