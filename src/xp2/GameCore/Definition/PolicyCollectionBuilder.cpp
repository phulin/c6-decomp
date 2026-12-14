#include "xp2/GameCore/Definition/PolicyCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22054c0
GameCore::Definition::Policy * PolicyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22054c0: push   r14
    0x22054c2: push   rbx
    0x22054c3: sub    rsp,0x28
    0x22054c7: mov    rbx,rdi
    0x22054ca: mov    edi,0xa0
    0x22054cf: call   1e72570 <operator new(unsigned long)@plt>
    0x22054d4: mov    r14,rax
    0x22054d7: xorps  xmm0,xmm0
    0x22054da: movaps XMMWORD PTR [r14+0x90],xmm0
    0x22054e2: movaps XMMWORD PTR [r14+0x80],xmm0
    0x22054ea: movaps XMMWORD PTR [r14+0x70],xmm0
    0x22054ef: movaps XMMWORD PTR [r14+0x60],xmm0
    0x22054f4: movaps XMMWORD PTR [r14+0x50],xmm0
    0x22054f9: movaps XMMWORD PTR [r14+0x40],xmm0
    0x22054fe: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2205503: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2205508: movaps XMMWORD PTR [r14+0x10],xmm0
    0x220550d: movaps XMMWORD PTR [r14],xmm0
    0x2205511: mov    rdi,r14
    0x2205514: call   1e61be0 <GameCore::Definition::Policy::Policy()@plt>
    0x2205519: mov    rax,QWORD PTR [rbx]
    0x220551c: xor    esi,esi
    0x220551e: mov    rdi,rbx
    0x2205521: call   QWORD PTR [rax+0xf8]
    0x2205527: mov    rdi,r14
    0x220552a: mov    esi,eax
    0x220552c: call   1f4e610 <GameCore::Definition::Policy::SetDatabaseRowId(int)@plt>
    0x2205531: mov    rax,QWORD PTR [rbx]
    0x2205534: mov    esi,0x1
    0x2205539: mov    rdi,rbx
    0x220553c: call   QWORD PTR [rax+0xd0]
    0x2205542: cmp    eax,0x5
    0x2205545: jne    220554e
    0x2205547: xor    esi,esi
    0x2205549: mov    rdi,r14
    0x220554c: jmp    2205565
    0x220554e: mov    rax,QWORD PTR [rbx]
    0x2205551: mov    esi,0x1
    0x2205556: mov    rdi,rbx
    0x2205559: call   QWORD PTR [rax+0xe8]
    0x220555f: mov    rdi,r14
    0x2205562: mov    rsi,rax
    0x2205565: call   1f76630 <GameCore::Definition::Policy::SetDescription(char const*)@plt>
    0x220556a: mov    rax,QWORD PTR [rbx]
    0x220556d: mov    esi,0x2
    0x2205572: mov    rdi,rbx
    0x2205575: call   QWORD PTR [rax+0xf0]
    0x220557b: movzx  esi,al
    0x220557e: mov    rdi,r14
    0x2205581: call   1dff4c0 <GameCore::Definition::Policy::SetIsExplicitUnlock(bool)@plt>
    0x2205586: mov    rax,QWORD PTR [rbx]
    0x2205589: mov    esi,0x3
    0x220558e: mov    rdi,rbx
    0x2205591: call   QWORD PTR [rax+0xe8]
    0x2205597: mov    rdi,r14
    0x220559a: mov    rsi,rax
    0x220559d: call   1f44380 <GameCore::Definition::Policy::SetGovernmentSlotType(char const*)@plt>
    0x22055a2: mov    rax,QWORD PTR [rbx]
    0x22055a5: mov    esi,0x4
    0x22055aa: mov    rdi,rbx
    0x22055ad: call   QWORD PTR [rax+0xe8]
    0x22055b3: mov    rdi,r14
    0x22055b6: mov    rsi,rax
    0x22055b9: call   1e7d760 <GameCore::Definition::Policy::SetName(char const*)@plt>
    0x22055be: mov    rax,QWORD PTR [rbx]
    0x22055c1: mov    esi,0x5
    0x22055c6: mov    rdi,rbx
    0x22055c9: call   QWORD PTR [rax+0xe8]
    0x22055cf: mov    rdi,r14
    0x22055d2: mov    rsi,rax
    0x22055d5: call   1e4c3c0 <GameCore::Definition::Policy::SetPolicyType(char const*)@plt>
    0x22055da: mov    rax,QWORD PTR [rbx]
    0x22055dd: mov    esi,0x6
    0x22055e2: mov    rdi,rbx
    0x22055e5: call   QWORD PTR [rax+0xd0]
    0x22055eb: cmp    eax,0x5
    0x22055ee: jne    22055f7
    0x22055f0: xor    esi,esi
    0x22055f2: mov    rdi,r14
    0x22055f5: jmp    220560e
    0x22055f7: mov    rax,QWORD PTR [rbx]
    0x22055fa: mov    esi,0x6
    0x22055ff: mov    rdi,rbx
    0x2205602: call   QWORD PTR [rax+0xe8]
    0x2205608: mov    rdi,r14
    0x220560b: mov    rsi,rax
    0x220560e: call   1f39af0 <GameCore::Definition::Policy::SetPrereqCivic(char const*)@plt>
    0x2205613: mov    rax,QWORD PTR [rbx]
    0x2205616: mov    esi,0x7
    0x220561b: mov    rdi,rbx
    0x220561e: call   QWORD PTR [rax+0xd0]
    0x2205624: cmp    eax,0x5
    0x2205627: jne    2205630
    0x2205629: xor    esi,esi
    0x220562b: mov    rdi,r14
    0x220562e: jmp    2205647
    0x2205630: mov    rax,QWORD PTR [rbx]
    0x2205633: mov    esi,0x7
    0x2205638: mov    rdi,rbx
    0x220563b: call   QWORD PTR [rax+0xe8]
    0x2205641: mov    rdi,r14
    0x2205644: mov    rsi,rax
    0x2205647: call   1e23cb0 <GameCore::Definition::Policy::SetPrereqTech(char const*)@plt>
    0x220564c: mov    rax,QWORD PTR [rbx]
    0x220564f: mov    esi,0x8
    0x2205654: mov    rdi,rbx
    0x2205657: call   QWORD PTR [rax+0xd0]
    0x220565d: cmp    eax,0x5
    0x2205660: jne    220567f
    0x2205662: mov    QWORD PTR [rsp+0x20],0x0
    0x220566b: lea    rbx,[rsp+0x18]
    0x2205670: lea    rsi,[rsp+0x20]
    0x2205675: mov    rdi,rbx
    0x2205678: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x220567d: jmp    22056a6
    0x220567f: mov    rax,QWORD PTR [rbx]
    0x2205682: mov    esi,0x8
    0x2205687: mov    rdi,rbx
    0x220568a: call   QWORD PTR [rax+0xf0]
    0x2205690: mov    BYTE PTR [rsp+0xf],al
    0x2205694: lea    rbx,[rsp+0x10]
    0x2205699: lea    rsi,[rsp+0xf]
    0x220569e: mov    rdi,rbx
    0x22056a1: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x22056a6: mov    rdi,r14
    0x22056a9: mov    rsi,rbx
    0x22056ac: call   1f54660 <GameCore::Definition::Policy::SetIsRequiresGovernmentUnlock(GameCore::Optional<bool> const&)@plt>
    0x22056b1: mov    rax,r14
    0x22056b4: add    rsp,0x28
    0x22056b8: pop    rbx
    0x22056b9: pop    r14
    0x22056bb: ret
    0x22056bc: mov    rbx,rax
    0x22056bf: mov    rdi,r14
    0x22056c2: call   1e79f60 <operator delete(void*)@plt>
    0x22056c7: mov    rdi,rbx
    0x22056ca: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22054c0);
}

// XP2 pending 0x22056d0
const char * PolicyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22056d0: lea    rax,[rip+0xc39749]        # 2e3ee20 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9200>
    0x22056d7: ret
    */
    xp2::unimplemented(0x22056d0);
}

// XP2 pending 0x22056e0
const char * PolicyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22056e0: lea    rax,[rip+0xc39757]        # 2e3ee3e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x921e>
    0x22056e7: ret
    */
    xp2::unimplemented(0x22056e0);
}

} // namespace xp2::GameCore::Definition
