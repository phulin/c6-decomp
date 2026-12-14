#include "xp2/GameCore/Definition/EraCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f7bf0
GameCore::Definition::Era * EraCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f7bf0: push   r15
    0x21f7bf2: push   r14
    0x21f7bf4: push   rbx
    0x21f7bf5: sub    rsp,0x10
    0x21f7bf9: mov    rbx,rdi
    0x21f7bfc: mov    edi,0x180
    0x21f7c01: call   1e72570 <operator new(unsigned long)@plt>
    0x21f7c06: mov    r14,rax
    0x21f7c09: xor    esi,esi
    0x21f7c0b: mov    edx,0x180
    0x21f7c10: mov    rdi,r14
    0x21f7c13: call   1f59c70 <memset@plt>
    0x21f7c18: mov    rdi,r14
    0x21f7c1b: call   1e65e90 <GameCore::Definition::Era::Era()@plt>
    0x21f7c20: mov    rax,QWORD PTR [rbx]
    0x21f7c23: xor    esi,esi
    0x21f7c25: mov    rdi,rbx
    0x21f7c28: call   QWORD PTR [rax+0xf8]
    0x21f7c2e: mov    rdi,r14
    0x21f7c31: mov    esi,eax
    0x21f7c33: call   1e7d770 <GameCore::Definition::Era::SetDatabaseRowId(int)@plt>
    0x21f7c38: mov    rax,QWORD PTR [rbx]
    0x21f7c3b: mov    esi,0x1
    0x21f7c40: mov    rdi,rbx
    0x21f7c43: call   QWORD PTR [rax+0xf8]
    0x21f7c49: mov    rdi,r14
    0x21f7c4c: mov    esi,eax
    0x21f7c4e: call   1e2bd20 <GameCore::Definition::Era::SetChronologyIndex(int)@plt>
    0x21f7c53: mov    rax,QWORD PTR [rbx]
    0x21f7c56: mov    esi,0x2
    0x21f7c5b: mov    rdi,rbx
    0x21f7c5e: call   QWORD PTR [rax+0xd0]
    0x21f7c64: cmp    eax,0x5
    0x21f7c67: jne    21f7c70
    0x21f7c69: xor    esi,esi
    0x21f7c6b: mov    rdi,r14
    0x21f7c6e: jmp    21f7c87
    0x21f7c70: mov    rax,QWORD PTR [rbx]
    0x21f7c73: mov    esi,0x2
    0x21f7c78: mov    rdi,rbx
    0x21f7c7b: call   QWORD PTR [rax+0xe8]
    0x21f7c81: mov    rdi,r14
    0x21f7c84: mov    rsi,rax
    0x21f7c87: call   1f76880 <GameCore::Definition::Era::SetDescription(char const*)@plt>
    0x21f7c8c: mov    rax,QWORD PTR [rbx]
    0x21f7c8f: mov    esi,0x3
    0x21f7c94: mov    rdi,rbx
    0x21f7c97: call   QWORD PTR [rax+0xf8]
    0x21f7c9d: mov    rdi,r14
    0x21f7ca0: mov    esi,eax
    0x21f7ca2: call   1ea32c0 <GameCore::Definition::Era::SetEmbarkedUnitStrength(int)@plt>
    0x21f7ca7: mov    rax,QWORD PTR [rbx]
    0x21f7caa: mov    esi,0x4
    0x21f7caf: mov    rdi,rbx
    0x21f7cb2: call   QWORD PTR [rax+0xd0]
    0x21f7cb8: cmp    eax,0x5
    0x21f7cbb: jne    21f7cc4
    0x21f7cbd: xor    esi,esi
    0x21f7cbf: mov    rdi,r14
    0x21f7cc2: jmp    21f7cdb
    0x21f7cc4: mov    rax,QWORD PTR [rbx]
    0x21f7cc7: mov    esi,0x4
    0x21f7ccc: mov    rdi,rbx
    0x21f7ccf: call   QWORD PTR [rax+0xe8]
    0x21f7cd5: mov    rdi,r14
    0x21f7cd8: mov    rsi,rax
    0x21f7cdb: call   1f1d830 <GameCore::Definition::Era::SetEraCivicBackgroundTexture(char const*)@plt>
    0x21f7ce0: mov    rax,QWORD PTR [rbx]
    0x21f7ce3: mov    esi,0x5
    0x21f7ce8: mov    rdi,rbx
    0x21f7ceb: call   QWORD PTR [rax+0xf8]
    0x21f7cf1: mov    rdi,r14
    0x21f7cf4: mov    esi,eax
    0x21f7cf6: call   1f7d1f0 <GameCore::Definition::Era::SetEraCivicBackgroundTextureOffsetX(int)@plt>
    0x21f7cfb: mov    rax,QWORD PTR [rbx]
    0x21f7cfe: mov    esi,0x6
    0x21f7d03: mov    rdi,rbx
    0x21f7d06: call   QWORD PTR [rax+0xd0]
    0x21f7d0c: cmp    eax,0x5
    0x21f7d0f: jne    21f7d18
    0x21f7d11: xor    esi,esi
    0x21f7d13: mov    rdi,r14
    0x21f7d16: jmp    21f7d2f
    0x21f7d18: mov    rax,QWORD PTR [rbx]
    0x21f7d1b: mov    esi,0x6
    0x21f7d20: mov    rdi,rbx
    0x21f7d23: call   QWORD PTR [rax+0xe8]
    0x21f7d29: mov    rdi,r14
    0x21f7d2c: mov    rsi,rax
    0x21f7d2f: call   1f92a10 <GameCore::Definition::Era::SetEraTechBackgroundTexture(char const*)@plt>
    0x21f7d34: mov    rax,QWORD PTR [rbx]
    0x21f7d37: mov    esi,0x7
    0x21f7d3c: mov    rdi,rbx
    0x21f7d3f: call   QWORD PTR [rax+0xf8]
    0x21f7d45: mov    rdi,r14
    0x21f7d48: mov    esi,eax
    0x21f7d4a: call   1e39c30 <GameCore::Definition::Era::SetEraTechBackgroundTextureOffsetX(int)@plt>
    0x21f7d4f: mov    rax,QWORD PTR [rbx]
    0x21f7d52: mov    esi,0x8
    0x21f7d57: mov    rdi,rbx
    0x21f7d5a: call   QWORD PTR [rax+0xe8]
    0x21f7d60: mov    rdi,r14
    0x21f7d63: mov    rsi,rax
    0x21f7d66: call   1e00c50 <GameCore::Definition::Era::SetEraType(char const*)@plt>
    0x21f7d6b: mov    rax,QWORD PTR [rbx]
    0x21f7d6e: mov    esi,0x9
    0x21f7d73: mov    rdi,rbx
    0x21f7d76: call   QWORD PTR [rax+0xf8]
    0x21f7d7c: mov    rdi,r14
    0x21f7d7f: mov    esi,eax
    0x21f7d81: call   1e55330 <GameCore::Definition::Era::SetGreatPersonBaseCost(int)@plt>
    0x21f7d86: mov    rax,QWORD PTR [rbx]
    0x21f7d89: mov    esi,0xa
    0x21f7d8e: mov    rdi,rbx
    0x21f7d91: call   QWORD PTR [rax+0xe8]
    0x21f7d97: mov    rdi,r14
    0x21f7d9a: mov    rsi,rax
    0x21f7d9d: call   1e84760 <GameCore::Definition::Era::SetName(char const*)@plt>
    0x21f7da2: mov    rax,QWORD PTR [rbx]
    0x21f7da5: mov    esi,0xb
    0x21f7daa: mov    rdi,rbx
    0x21f7dad: call   QWORD PTR [rax+0xd0]
    0x21f7db3: cmp    eax,0x5
    0x21f7db6: jne    21f7dd2
    0x21f7db8: mov    QWORD PTR [rsp],0x0
    0x21f7dc0: lea    r15,[rsp+0x8]
    0x21f7dc5: mov    rsi,rsp
    0x21f7dc8: mov    rdi,r15
    0x21f7dcb: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f7dd0: jmp    21f7df6
    0x21f7dd2: mov    rax,QWORD PTR [rbx]
    0x21f7dd5: mov    esi,0xb
    0x21f7dda: mov    rdi,rbx
    0x21f7ddd: call   QWORD PTR [rax+0xf8]
    0x21f7de3: mov    DWORD PTR [rsp],eax
    0x21f7de6: lea    r15,[rsp+0x8]
    0x21f7deb: mov    rsi,rsp
    0x21f7dee: mov    rdi,r15
    0x21f7df1: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f7df6: mov    rdi,r14
    0x21f7df9: mov    rsi,r15
    0x21f7dfc: call   1edfd20 <GameCore::Definition::Era::SetTechTreeLayoutMethod(GameCore::Optional<int> const&)@plt>
    0x21f7e01: mov    rax,QWORD PTR [rbx]
    0x21f7e04: mov    esi,0xc
    0x21f7e09: mov    rdi,rbx
    0x21f7e0c: call   QWORD PTR [rax+0xd0]
    0x21f7e12: cmp    eax,0x5
    0x21f7e15: jne    21f7e1e
    0x21f7e17: xor    esi,esi
    0x21f7e19: mov    rdi,r14
    0x21f7e1c: jmp    21f7e35
    0x21f7e1e: mov    rax,QWORD PTR [rbx]
    0x21f7e21: mov    esi,0xc
    0x21f7e26: mov    rdi,rbx
    0x21f7e29: call   QWORD PTR [rax+0xe8]
    0x21f7e2f: mov    rdi,r14
    0x21f7e32: mov    rsi,rax
    0x21f7e35: call   1f70590 <GameCore::Definition::Era::SetWarmongerLevelDescription(char const*)@plt>
    0x21f7e3a: mov    rax,QWORD PTR [rbx]
    0x21f7e3d: mov    esi,0xd
    0x21f7e42: mov    rdi,rbx
    0x21f7e45: call   QWORD PTR [rax+0xf8]
    0x21f7e4b: mov    rdi,r14
    0x21f7e4e: mov    esi,eax
    0x21f7e50: call   1e3ac30 <GameCore::Definition::Era::SetWarmongerPoints(int)@plt>
    0x21f7e55: mov    rax,r14
    0x21f7e58: add    rsp,0x10
    0x21f7e5c: pop    rbx
    0x21f7e5d: pop    r14
    0x21f7e5f: pop    r15
    0x21f7e61: ret
    0x21f7e62: mov    rbx,rax
    0x21f7e65: mov    rdi,r14
    0x21f7e68: call   1e79f60 <operator delete(void*)@plt>
    0x21f7e6d: mov    rdi,rbx
    0x21f7e70: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f7bf0);
}

// XP2 pending 0x21f7e80
const char * EraCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f7e80: lea    rax,[rip+0xc42839]        # 2e3a6c0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4aa0>
    0x21f7e87: ret
    */
    xp2::unimplemented(0x21f7e80);
}

// XP2 pending 0x21f7e90
const char * EraCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f7e90: lea    rax,[rip+0xc42843]        # 2e3a6da <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4aba>
    0x21f7e97: ret
    */
    xp2::unimplemented(0x21f7e90);
}

} // namespace xp2::GameCore::Definition
