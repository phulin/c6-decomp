#include "xp2/GameCore/Definition/Era_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f8150
GameCore::Definition::Era_XP2 * Era_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f8150: push   r15
    0x21f8152: push   r14
    0x21f8154: push   rbx
    0x21f8155: sub    rsp,0x10
    0x21f8159: mov    rbx,rdi
    0x21f815c: mov    edi,0x40
    0x21f8161: call   1e72570 <operator new(unsigned long)@plt>
    0x21f8166: mov    r14,rax
    0x21f8169: xorps  xmm0,xmm0
    0x21f816c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f8171: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f8176: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f817b: movaps XMMWORD PTR [r14],xmm0
    0x21f817f: mov    rdi,r14
    0x21f8182: call   1ef02f0 <GameCore::Definition::Era_XP2::Era_XP2()@plt>
    0x21f8187: mov    rax,QWORD PTR [rbx]
    0x21f818a: xor    esi,esi
    0x21f818c: mov    rdi,rbx
    0x21f818f: call   QWORD PTR [rax+0xf8]
    0x21f8195: mov    rdi,r14
    0x21f8198: mov    esi,eax
    0x21f819a: call   1fa7730 <GameCore::Definition::Era_XP2::SetDatabaseRowId(int)@plt>
    0x21f819f: mov    rax,QWORD PTR [rbx]
    0x21f81a2: mov    esi,0x1
    0x21f81a7: mov    rdi,rbx
    0x21f81aa: call   QWORD PTR [rax+0xd0]
    0x21f81b0: cmp    eax,0x5
    0x21f81b3: jne    21f81cf
    0x21f81b5: mov    QWORD PTR [rsp],0x0
    0x21f81bd: lea    r15,[rsp+0x8]
    0x21f81c2: mov    rsi,rsp
    0x21f81c5: mov    rdi,r15
    0x21f81c8: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f81cd: jmp    21f81f3
    0x21f81cf: mov    rax,QWORD PTR [rbx]
    0x21f81d2: mov    esi,0x1
    0x21f81d7: mov    rdi,rbx
    0x21f81da: call   QWORD PTR [rax+0xf8]
    0x21f81e0: mov    DWORD PTR [rsp],eax
    0x21f81e3: lea    r15,[rsp+0x8]
    0x21f81e8: mov    rsi,rsp
    0x21f81eb: mov    rdi,r15
    0x21f81ee: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f81f3: mov    rdi,r14
    0x21f81f6: mov    rsi,r15
    0x21f81f9: call   1ee8160 <GameCore::Definition::Era_XP2::SetEraScoreThresholdShift(GameCore::Optional<int> const&)@plt>
    0x21f81fe: mov    rax,QWORD PTR [rbx]
    0x21f8201: mov    esi,0x2
    0x21f8206: mov    rdi,rbx
    0x21f8209: call   QWORD PTR [rax+0xe8]
    0x21f820f: mov    rdi,r14
    0x21f8212: mov    rsi,rax
    0x21f8215: call   1f2ead0 <GameCore::Definition::Era_XP2::SetEraType(char const*)@plt>
    0x21f821a: mov    rax,QWORD PTR [rbx]
    0x21f821d: mov    esi,0x3
    0x21f8222: mov    rdi,rbx
    0x21f8225: call   QWORD PTR [rax+0xf8]
    0x21f822b: mov    rdi,r14
    0x21f822e: mov    esi,eax
    0x21f8230: call   1f87bd0 <GameCore::Definition::Era_XP2::SetGrievanceDecayRate(int)@plt>
    0x21f8235: mov    rax,QWORD PTR [rbx]
    0x21f8238: mov    esi,0x4
    0x21f823d: mov    rdi,rbx
    0x21f8240: call   QWORD PTR [rax+0xf8]
    0x21f8246: mov    rdi,r14
    0x21f8249: mov    esi,eax
    0x21f824b: call   1f01900 <GameCore::Definition::Era_XP2::SetTensionDecayRate(int)@plt>
    0x21f8250: mov    rax,QWORD PTR [rbx]
    0x21f8253: mov    esi,0x5
    0x21f8258: mov    rdi,rbx
    0x21f825b: call   QWORD PTR [rax+0xd0]
    0x21f8261: cmp    eax,0x5
    0x21f8264: jne    21f8280
    0x21f8266: mov    QWORD PTR [rsp],0x0
    0x21f826e: lea    rbx,[rsp+0x8]
    0x21f8273: mov    rsi,rsp
    0x21f8276: mov    rdi,rbx
    0x21f8279: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f827e: jmp    21f82a4
    0x21f8280: mov    rax,QWORD PTR [rbx]
    0x21f8283: mov    esi,0x5
    0x21f8288: mov    rdi,rbx
    0x21f828b: call   QWORD PTR [rax+0xf8]
    0x21f8291: mov    DWORD PTR [rsp],eax
    0x21f8294: lea    rbx,[rsp+0x8]
    0x21f8299: mov    rsi,rsp
    0x21f829c: mov    rdi,rbx
    0x21f829f: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f82a4: mov    rdi,r14
    0x21f82a7: mov    rsi,rbx
    0x21f82aa: call   1f4b980 <GameCore::Definition::Era_XP2::SetTradeRouteMinimumEndTurnChange(GameCore::Optional<int> const&)@plt>
    0x21f82af: mov    rax,r14
    0x21f82b2: add    rsp,0x10
    0x21f82b6: pop    rbx
    0x21f82b7: pop    r14
    0x21f82b9: pop    r15
    0x21f82bb: ret
    0x21f82bc: mov    rbx,rax
    0x21f82bf: mov    rdi,r14
    0x21f82c2: call   1e79f60 <operator delete(void*)@plt>
    0x21f82c7: mov    rdi,rbx
    0x21f82ca: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f8150);
}

// XP2 pending 0x21f82d0
const char * Era_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f82d0: lea    rax,[rip+0xc425c7]        # 2e3a89e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4c7e>
    0x21f82d7: ret
    */
    xp2::unimplemented(0x21f82d0);
}

// XP2 pending 0x21f82e0
const char * Era_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f82e0: lea    rax,[rip+0xc425d5]        # 2e3a8bc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4c9c>
    0x21f82e7: ret
    */
    xp2::unimplemented(0x21f82e0);
}

} // namespace xp2::GameCore::Definition
