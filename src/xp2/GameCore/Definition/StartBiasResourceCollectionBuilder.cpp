#include "xp2/GameCore/Definition/StartBiasResourceCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2217da0
GameCore::Definition::StartBiasResource * StartBiasResourceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2217da0: push   r14
    0x2217da2: push   rbx
    0x2217da3: push   rax
    0x2217da4: mov    r14,rdi
    0x2217da7: mov    edi,0x40
    0x2217dac: call   1e72570 <operator new(unsigned long)@plt>
    0x2217db1: mov    rbx,rax
    0x2217db4: xorps  xmm0,xmm0
    0x2217db7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2217dbb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2217dbf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2217dc3: movaps XMMWORD PTR [rbx],xmm0
    0x2217dc6: mov    rdi,rbx
    0x2217dc9: call   1f0d580 <GameCore::Definition::StartBiasResource::StartBiasResource()@plt>
    0x2217dce: mov    rax,QWORD PTR [r14]
    0x2217dd1: xor    esi,esi
    0x2217dd3: mov    rdi,r14
    0x2217dd6: call   QWORD PTR [rax+0xf8]
    0x2217ddc: mov    rdi,rbx
    0x2217ddf: mov    esi,eax
    0x2217de1: call   1f3d3f0 <GameCore::Definition::StartBiasResource::SetDatabaseRowId(int)@plt>
    0x2217de6: mov    rax,QWORD PTR [r14]
    0x2217de9: mov    esi,0x1
    0x2217dee: mov    rdi,r14
    0x2217df1: call   QWORD PTR [rax+0xe8]
    0x2217df7: mov    rdi,rbx
    0x2217dfa: mov    rsi,rax
    0x2217dfd: call   1f55790 <GameCore::Definition::StartBiasResource::SetCivilizationType(char const*)@plt>
    0x2217e02: mov    rax,QWORD PTR [r14]
    0x2217e05: mov    esi,0x2
    0x2217e0a: mov    rdi,r14
    0x2217e0d: call   QWORD PTR [rax+0xe8]
    0x2217e13: mov    rdi,rbx
    0x2217e16: mov    rsi,rax
    0x2217e19: call   1f8bab0 <GameCore::Definition::StartBiasResource::SetResourceType(char const*)@plt>
    0x2217e1e: mov    rax,QWORD PTR [r14]
    0x2217e21: mov    esi,0x3
    0x2217e26: mov    rdi,r14
    0x2217e29: call   QWORD PTR [rax+0xf8]
    0x2217e2f: mov    rdi,rbx
    0x2217e32: mov    esi,eax
    0x2217e34: call   1ed5c70 <GameCore::Definition::StartBiasResource::SetTier(int)@plt>
    0x2217e39: mov    rax,rbx
    0x2217e3c: add    rsp,0x8
    0x2217e40: pop    rbx
    0x2217e41: pop    r14
    0x2217e43: ret
    0x2217e44: mov    r14,rax
    0x2217e47: mov    rdi,rbx
    0x2217e4a: call   1e79f60 <operator delete(void*)@plt>
    0x2217e4f: mov    rdi,r14
    0x2217e52: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2217da0);
}

// XP2 pending 0x2217e60
const char * StartBiasResourceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2217e60: lea    rax,[rip+0xc298b2]        # 2e41719 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbaf9>
    0x2217e67: ret
    */
    xp2::unimplemented(0x2217e60);
}

// XP2 pending 0x2217e70
const char * StartBiasResourceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2217e70: lea    rax,[rip+0xc298ca]        # 2e41741 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbb21>
    0x2217e77: ret
    */
    xp2::unimplemented(0x2217e70);
}

} // namespace xp2::GameCore::Definition
