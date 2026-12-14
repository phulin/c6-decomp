#include "xp2/GameCore/Definition/TraitCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221a240
GameCore::Definition::Trait * TraitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221a240: push   r14
    0x221a242: push   rbx
    0x221a243: push   rax
    0x221a244: mov    r14,rdi
    0x221a247: mov    edi,0x68
    0x221a24c: call   1e72570 <operator new(unsigned long)@plt>
    0x221a251: mov    rbx,rax
    0x221a254: xorps  xmm0,xmm0
    0x221a257: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x221a25b: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x221a25f: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221a263: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221a267: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221a26b: movaps XMMWORD PTR [rbx],xmm0
    0x221a26e: mov    QWORD PTR [rbx+0x60],0x0
    0x221a276: mov    rdi,rbx
    0x221a279: call   1e948f0 <GameCore::Definition::Trait::Trait()@plt>
    0x221a27e: mov    rax,QWORD PTR [r14]
    0x221a281: xor    esi,esi
    0x221a283: mov    rdi,r14
    0x221a286: call   QWORD PTR [rax+0xf8]
    0x221a28c: mov    rdi,rbx
    0x221a28f: mov    esi,eax
    0x221a291: call   1f64a00 <GameCore::Definition::Trait::SetDatabaseRowId(int)@plt>
    0x221a296: mov    rax,QWORD PTR [r14]
    0x221a299: mov    esi,0x1
    0x221a29e: mov    rdi,r14
    0x221a2a1: call   QWORD PTR [rax+0xd0]
    0x221a2a7: cmp    eax,0x5
    0x221a2aa: jne    221a2b3
    0x221a2ac: xor    esi,esi
    0x221a2ae: mov    rdi,rbx
    0x221a2b1: jmp    221a2ca
    0x221a2b3: mov    rax,QWORD PTR [r14]
    0x221a2b6: mov    esi,0x1
    0x221a2bb: mov    rdi,r14
    0x221a2be: call   QWORD PTR [rax+0xe8]
    0x221a2c4: mov    rdi,rbx
    0x221a2c7: mov    rsi,rax
    0x221a2ca: call   1f69440 <GameCore::Definition::Trait::SetDescription(char const*)@plt>
    0x221a2cf: mov    rax,QWORD PTR [r14]
    0x221a2d2: mov    esi,0x2
    0x221a2d7: mov    rdi,r14
    0x221a2da: call   QWORD PTR [rax+0xf0]
    0x221a2e0: movzx  esi,al
    0x221a2e3: mov    rdi,rbx
    0x221a2e6: call   1e35760 <GameCore::Definition::Trait::SetIsInternalOnly(bool)@plt>
    0x221a2eb: mov    rax,QWORD PTR [r14]
    0x221a2ee: mov    esi,0x3
    0x221a2f3: mov    rdi,r14
    0x221a2f6: call   QWORD PTR [rax+0xd0]
    0x221a2fc: cmp    eax,0x5
    0x221a2ff: jne    221a308
    0x221a301: xor    esi,esi
    0x221a303: mov    rdi,rbx
    0x221a306: jmp    221a31f
    0x221a308: mov    rax,QWORD PTR [r14]
    0x221a30b: mov    esi,0x3
    0x221a310: mov    rdi,r14
    0x221a313: call   QWORD PTR [rax+0xe8]
    0x221a319: mov    rdi,rbx
    0x221a31c: mov    rsi,rax
    0x221a31f: call   1f14100 <GameCore::Definition::Trait::SetName(char const*)@plt>
    0x221a324: mov    rax,QWORD PTR [r14]
    0x221a327: mov    esi,0x4
    0x221a32c: mov    rdi,r14
    0x221a32f: call   QWORD PTR [rax+0xe8]
    0x221a335: mov    rdi,rbx
    0x221a338: mov    rsi,rax
    0x221a33b: call   1fa2ee0 <GameCore::Definition::Trait::SetTraitType(char const*)@plt>
    0x221a340: mov    rax,rbx
    0x221a343: add    rsp,0x8
    0x221a347: pop    rbx
    0x221a348: pop    r14
    0x221a34a: ret
    0x221a34b: mov    r14,rax
    0x221a34e: mov    rdi,rbx
    0x221a351: call   1e79f60 <operator delete(void*)@plt>
    0x221a356: mov    rdi,r14
    0x221a359: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221a240);
}

// XP2 pending 0x221a360
const char * TraitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221a360: lea    rax,[rip+0xc280ba]        # 2e42421 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc801>
    0x221a367: ret
    */
    xp2::unimplemented(0x221a360);
}

// XP2 pending 0x221a370
const char * TraitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221a370: lea    rax,[rip+0xc280c6]        # 2e4243d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc81d>
    0x221a377: ret
    */
    xp2::unimplemented(0x221a370);
}

} // namespace xp2::GameCore::Definition
