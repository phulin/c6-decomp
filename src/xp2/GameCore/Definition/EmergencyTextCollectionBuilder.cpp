#include "xp2/GameCore/Definition/EmergencyTextCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f77f0
GameCore::Definition::EmergencyText * EmergencyTextCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f77f0: push   r14
    0x21f77f2: push   rbx
    0x21f77f3: push   rax
    0x21f77f4: mov    rbx,rdi
    0x21f77f7: mov    edi,0x88
    0x21f77fc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f7801: mov    r14,rax
    0x21f7804: xorps  xmm0,xmm0
    0x21f7807: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21f780c: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21f7811: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f7816: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f781b: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f7820: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f7825: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f782a: movaps XMMWORD PTR [r14],xmm0
    0x21f782e: mov    QWORD PTR [r14+0x80],0x0
    0x21f7839: mov    rdi,r14
    0x21f783c: call   1e0a6e0 <GameCore::Definition::EmergencyText::EmergencyText()@plt>
    0x21f7841: mov    rax,QWORD PTR [rbx]
    0x21f7844: xor    esi,esi
    0x21f7846: mov    rdi,rbx
    0x21f7849: call   QWORD PTR [rax+0xf8]
    0x21f784f: mov    rdi,r14
    0x21f7852: mov    esi,eax
    0x21f7854: call   1fa2c00 <GameCore::Definition::EmergencyText::SetDatabaseRowId(int)@plt>
    0x21f7859: mov    rax,QWORD PTR [rbx]
    0x21f785c: mov    esi,0x1
    0x21f7861: mov    rdi,rbx
    0x21f7864: call   QWORD PTR [rax+0xd0]
    0x21f786a: cmp    eax,0x5
    0x21f786d: jne    21f7876
    0x21f786f: xor    esi,esi
    0x21f7871: mov    rdi,r14
    0x21f7874: jmp    21f788d
    0x21f7876: mov    rax,QWORD PTR [rbx]
    0x21f7879: mov    esi,0x1
    0x21f787e: mov    rdi,rbx
    0x21f7881: call   QWORD PTR [rax+0xe8]
    0x21f7887: mov    rdi,r14
    0x21f788a: mov    rsi,rax
    0x21f788d: call   1ea1640 <GameCore::Definition::EmergencyText::SetDescription(char const*)@plt>
    0x21f7892: mov    rax,QWORD PTR [rbx]
    0x21f7895: mov    esi,0x2
    0x21f789a: mov    rdi,rbx
    0x21f789d: call   QWORD PTR [rax+0xd0]
    0x21f78a3: cmp    eax,0x5
    0x21f78a6: jne    21f78af
    0x21f78a8: xor    esi,esi
    0x21f78aa: mov    rdi,r14
    0x21f78ad: jmp    21f78c6
    0x21f78af: mov    rax,QWORD PTR [rbx]
    0x21f78b2: mov    esi,0x2
    0x21f78b7: mov    rdi,rbx
    0x21f78ba: call   QWORD PTR [rax+0xe8]
    0x21f78c0: mov    rdi,r14
    0x21f78c3: mov    rsi,rax
    0x21f78c6: call   1e3e8c0 <GameCore::Definition::EmergencyText::SetDescriptionShorter(char const*)@plt>
    0x21f78cb: mov    rax,QWORD PTR [rbx]
    0x21f78ce: mov    esi,0x3
    0x21f78d3: mov    rdi,rbx
    0x21f78d6: call   QWORD PTR [rax+0xd0]
    0x21f78dc: cmp    eax,0x5
    0x21f78df: jne    21f78e8
    0x21f78e1: xor    esi,esi
    0x21f78e3: mov    rdi,r14
    0x21f78e6: jmp    21f78ff
    0x21f78e8: mov    rax,QWORD PTR [rbx]
    0x21f78eb: mov    esi,0x3
    0x21f78f0: mov    rdi,rbx
    0x21f78f3: call   QWORD PTR [rax+0xe8]
    0x21f78f9: mov    rdi,r14
    0x21f78fc: mov    rsi,rax
    0x21f78ff: call   1f48960 <GameCore::Definition::EmergencyText::SetExtraEffects(char const*)@plt>
    0x21f7904: mov    rax,QWORD PTR [rbx]
    0x21f7907: mov    esi,0x4
    0x21f790c: mov    rdi,rbx
    0x21f790f: call   QWORD PTR [rax+0xd0]
    0x21f7915: cmp    eax,0x5
    0x21f7918: jne    21f7921
    0x21f791a: xor    esi,esi
    0x21f791c: mov    rdi,r14
    0x21f791f: jmp    21f7938
    0x21f7921: mov    rax,QWORD PTR [rbx]
    0x21f7924: mov    esi,0x4
    0x21f7929: mov    rdi,rbx
    0x21f792c: call   QWORD PTR [rax+0xe8]
    0x21f7932: mov    rdi,r14
    0x21f7935: mov    rsi,rax
    0x21f7938: call   1ef0e00 <GameCore::Definition::EmergencyText::SetExtraFailureRewards(char const*)@plt>
    0x21f793d: mov    rax,QWORD PTR [rbx]
    0x21f7940: mov    esi,0x5
    0x21f7945: mov    rdi,rbx
    0x21f7948: call   QWORD PTR [rax+0xd0]
    0x21f794e: cmp    eax,0x5
    0x21f7951: jne    21f795a
    0x21f7953: xor    esi,esi
    0x21f7955: mov    rdi,r14
    0x21f7958: jmp    21f7971
    0x21f795a: mov    rax,QWORD PTR [rbx]
    0x21f795d: mov    esi,0x5
    0x21f7962: mov    rdi,rbx
    0x21f7965: call   QWORD PTR [rax+0xe8]
    0x21f796b: mov    rdi,r14
    0x21f796e: mov    rsi,rax
    0x21f7971: call   1ed6e40 <GameCore::Definition::EmergencyText::SetExtraRewards(char const*)@plt>
    0x21f7976: mov    rax,QWORD PTR [rbx]
    0x21f7979: mov    esi,0x6
    0x21f797e: mov    rdi,rbx
    0x21f7981: call   QWORD PTR [rax+0xd0]
    0x21f7987: cmp    eax,0x5
    0x21f798a: jne    21f7993
    0x21f798c: xor    esi,esi
    0x21f798e: mov    rdi,r14
    0x21f7991: jmp    21f79aa
    0x21f7993: mov    rax,QWORD PTR [rbx]
    0x21f7996: mov    esi,0x6
    0x21f799b: mov    rdi,rbx
    0x21f799e: call   QWORD PTR [rax+0xe8]
    0x21f79a4: mov    rdi,r14
    0x21f79a7: mov    rsi,rax
    0x21f79aa: call   1f7cc60 <GameCore::Definition::EmergencyText::SetFlavor(char const*)@plt>
    0x21f79af: mov    rax,QWORD PTR [rbx]
    0x21f79b2: mov    esi,0x7
    0x21f79b7: mov    rdi,rbx
    0x21f79ba: call   QWORD PTR [rax+0xe8]
    0x21f79c0: mov    rdi,r14
    0x21f79c3: mov    rsi,rax
    0x21f79c6: call   1f0fc50 <GameCore::Definition::EmergencyText::SetType(char const*)@plt>
    0x21f79cb: mov    rax,r14
    0x21f79ce: add    rsp,0x8
    0x21f79d2: pop    rbx
    0x21f79d3: pop    r14
    0x21f79d5: ret
    0x21f79d6: mov    rbx,rax
    0x21f79d9: mov    rdi,r14
    0x21f79dc: call   1e79f60 <operator delete(void*)@plt>
    0x21f79e1: mov    rdi,rbx
    0x21f79e4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f77f0);
}

// XP2 pending 0x21f79f0
const char * EmergencyTextCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f79f0: lea    rax,[rip+0xc42c15]        # 2e3a60c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x49ec>
    0x21f79f7: ret
    */
    xp2::unimplemented(0x21f79f0);
}

// XP2 pending 0x21f7a00
const char * EmergencyTextCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f7a00: lea    rax,[rip+0xc42c29]        # 2e3a630 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4a10>
    0x21f7a07: ret
    */
    xp2::unimplemented(0x21f7a00);
}

} // namespace xp2::GameCore::Definition
