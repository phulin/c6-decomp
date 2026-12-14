#include "xp2/GameCore/Definition/StartBiasRiverCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2217ec0
GameCore::Definition::StartBiasRiver * StartBiasRiverCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2217ec0: push   r14
    0x2217ec2: push   rbx
    0x2217ec3: push   rax
    0x2217ec4: mov    r14,rdi
    0x2217ec7: mov    edi,0x30
    0x2217ecc: call   1e72570 <operator new(unsigned long)@plt>
    0x2217ed1: mov    rbx,rax
    0x2217ed4: xorps  xmm0,xmm0
    0x2217ed7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2217edb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2217edf: movaps XMMWORD PTR [rbx],xmm0
    0x2217ee2: mov    rdi,rbx
    0x2217ee5: call   1ef0120 <GameCore::Definition::StartBiasRiver::StartBiasRiver()@plt>
    0x2217eea: mov    rax,QWORD PTR [r14]
    0x2217eed: xor    esi,esi
    0x2217eef: mov    rdi,r14
    0x2217ef2: call   QWORD PTR [rax+0xf8]
    0x2217ef8: mov    rdi,rbx
    0x2217efb: mov    esi,eax
    0x2217efd: call   1e9b710 <GameCore::Definition::StartBiasRiver::SetDatabaseRowId(int)@plt>
    0x2217f02: mov    rax,QWORD PTR [r14]
    0x2217f05: mov    esi,0x1
    0x2217f0a: mov    rdi,r14
    0x2217f0d: call   QWORD PTR [rax+0xe8]
    0x2217f13: mov    rdi,rbx
    0x2217f16: mov    rsi,rax
    0x2217f19: call   1fa7930 <GameCore::Definition::StartBiasRiver::SetCivilizationType(char const*)@plt>
    0x2217f1e: mov    rax,QWORD PTR [r14]
    0x2217f21: mov    esi,0x2
    0x2217f26: mov    rdi,r14
    0x2217f29: call   QWORD PTR [rax+0xf8]
    0x2217f2f: mov    rdi,rbx
    0x2217f32: mov    esi,eax
    0x2217f34: call   1e26070 <GameCore::Definition::StartBiasRiver::SetTier(int)@plt>
    0x2217f39: mov    rax,rbx
    0x2217f3c: add    rsp,0x8
    0x2217f40: pop    rbx
    0x2217f41: pop    r14
    0x2217f43: ret
    0x2217f44: mov    r14,rax
    0x2217f47: mov    rdi,rbx
    0x2217f4a: call   1e79f60 <operator delete(void*)@plt>
    0x2217f4f: mov    rdi,r14
    0x2217f52: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2217ec0);
}

// XP2 pending 0x2217f60
const char * StartBiasRiverCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2217f60: lea    rax,[rip+0xc29834]        # 2e4179b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbb7b>
    0x2217f67: ret
    */
    xp2::unimplemented(0x2217f60);
}

// XP2 pending 0x2217f70
const char * StartBiasRiverCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2217f70: lea    rax,[rip+0xc29849]        # 2e417c0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbba0>
    0x2217f77: ret
    */
    xp2::unimplemented(0x2217f70);
}

} // namespace xp2::GameCore::Definition
