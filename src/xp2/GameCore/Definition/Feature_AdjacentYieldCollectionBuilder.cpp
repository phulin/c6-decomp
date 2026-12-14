#include "xp2/GameCore/Definition/Feature_AdjacentYieldCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f9260
GameCore::Definition::Feature_AdjacentYield * Feature_AdjacentYieldCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f9260: push   r14
    0x21f9262: push   rbx
    0x21f9263: push   rax
    0x21f9264: mov    r14,rdi
    0x21f9267: mov    edi,0x38
    0x21f926c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f9271: mov    rbx,rax
    0x21f9274: xorps  xmm0,xmm0
    0x21f9277: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f927b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f927f: movaps XMMWORD PTR [rbx],xmm0
    0x21f9282: mov    QWORD PTR [rbx+0x30],0x0
    0x21f928a: mov    rdi,rbx
    0x21f928d: call   1e68180 <GameCore::Definition::Feature_AdjacentYield::Feature_AdjacentYield()@plt>
    0x21f9292: mov    rax,QWORD PTR [r14]
    0x21f9295: xor    esi,esi
    0x21f9297: mov    rdi,r14
    0x21f929a: call   QWORD PTR [rax+0xf8]
    0x21f92a0: mov    rdi,rbx
    0x21f92a3: mov    esi,eax
    0x21f92a5: call   1f15a20 <GameCore::Definition::Feature_AdjacentYield::SetDatabaseRowId(int)@plt>
    0x21f92aa: mov    rax,QWORD PTR [r14]
    0x21f92ad: mov    esi,0x1
    0x21f92b2: mov    rdi,r14
    0x21f92b5: call   QWORD PTR [rax+0xe8]
    0x21f92bb: mov    rdi,rbx
    0x21f92be: mov    rsi,rax
    0x21f92c1: call   1e5a030 <GameCore::Definition::Feature_AdjacentYield::SetFeatureType(char const*)@plt>
    0x21f92c6: mov    rax,QWORD PTR [r14]
    0x21f92c9: mov    esi,0x2
    0x21f92ce: mov    rdi,r14
    0x21f92d1: call   QWORD PTR [rax+0xf8]
    0x21f92d7: mov    rdi,rbx
    0x21f92da: mov    esi,eax
    0x21f92dc: call   1ebb510 <GameCore::Definition::Feature_AdjacentYield::SetYieldChange(int)@plt>
    0x21f92e1: mov    rax,QWORD PTR [r14]
    0x21f92e4: mov    esi,0x3
    0x21f92e9: mov    rdi,r14
    0x21f92ec: call   QWORD PTR [rax+0xe8]
    0x21f92f2: mov    rdi,rbx
    0x21f92f5: mov    rsi,rax
    0x21f92f8: call   1e4aa80 <GameCore::Definition::Feature_AdjacentYield::SetYieldType(char const*)@plt>
    0x21f92fd: mov    rax,rbx
    0x21f9300: add    rsp,0x8
    0x21f9304: pop    rbx
    0x21f9305: pop    r14
    0x21f9307: ret
    0x21f9308: mov    r14,rax
    0x21f930b: mov    rdi,rbx
    0x21f930e: call   1e79f60 <operator delete(void*)@plt>
    0x21f9313: mov    rdi,r14
    0x21f9316: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f9260);
}

// XP2 pending 0x21f9320
const char * Feature_AdjacentYieldCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f9320: lea    rax,[rip+0xc41ab2]        # 2e3add9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x51b9>
    0x21f9327: ret
    */
    xp2::unimplemented(0x21f9320);
}

// XP2 pending 0x21f9330
const char * Feature_AdjacentYieldCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f9330: lea    rax,[rip+0xc41ace]        # 2e3ae05 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x51e5>
    0x21f9337: ret
    */
    xp2::unimplemented(0x21f9330);
}

} // namespace xp2::GameCore::Definition
