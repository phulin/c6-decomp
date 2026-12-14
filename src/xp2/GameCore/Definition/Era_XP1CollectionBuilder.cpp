#include "xp2/GameCore/Definition/Era_XP1CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f7f80
GameCore::Definition::Era_XP1 * Era_XP1CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f7f80: push   r15
    0x21f7f82: push   r14
    0x21f7f84: push   rbx
    0x21f7f85: sub    rsp,0x10
    0x21f7f89: mov    rbx,rdi
    0x21f7f8c: mov    edi,0x38
    0x21f7f91: call   1e72570 <operator new(unsigned long)@plt>
    0x21f7f96: mov    r14,rax
    0x21f7f99: xorps  xmm0,xmm0
    0x21f7f9c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f7fa1: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f7fa6: movaps XMMWORD PTR [r14],xmm0
    0x21f7faa: mov    QWORD PTR [r14+0x30],0x0
    0x21f7fb2: mov    rdi,r14
    0x21f7fb5: call   1ec5690 <GameCore::Definition::Era_XP1::Era_XP1()@plt>
    0x21f7fba: mov    rax,QWORD PTR [rbx]
    0x21f7fbd: xor    esi,esi
    0x21f7fbf: mov    rdi,rbx
    0x21f7fc2: call   QWORD PTR [rax+0xf8]
    0x21f7fc8: mov    rdi,r14
    0x21f7fcb: mov    esi,eax
    0x21f7fcd: call   1e95d40 <GameCore::Definition::Era_XP1::SetDatabaseRowId(int)@plt>
    0x21f7fd2: mov    rax,QWORD PTR [rbx]
    0x21f7fd5: mov    esi,0x1
    0x21f7fda: mov    rdi,rbx
    0x21f7fdd: call   QWORD PTR [rax+0xe8]
    0x21f7fe3: mov    rdi,r14
    0x21f7fe6: mov    rsi,rax
    0x21f7fe9: call   1f93770 <GameCore::Definition::Era_XP1::SetEraType(char const*)@plt>
    0x21f7fee: mov    rax,QWORD PTR [rbx]
    0x21f7ff1: mov    esi,0x2
    0x21f7ff6: mov    rdi,rbx
    0x21f7ff9: call   QWORD PTR [rax+0xd0]
    0x21f7fff: cmp    eax,0x5
    0x21f8002: jne    21f801e
    0x21f8004: mov    QWORD PTR [rsp],0x0
    0x21f800c: lea    r15,[rsp+0x8]
    0x21f8011: mov    rsi,rsp
    0x21f8014: mov    rdi,r15
    0x21f8017: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f801c: jmp    21f8042
    0x21f801e: mov    rax,QWORD PTR [rbx]
    0x21f8021: mov    esi,0x2
    0x21f8026: mov    rdi,rbx
    0x21f8029: call   QWORD PTR [rax+0xf8]
    0x21f802f: mov    DWORD PTR [rsp],eax
    0x21f8032: lea    r15,[rsp+0x8]
    0x21f8037: mov    rsi,rsp
    0x21f803a: mov    rdi,r15
    0x21f803d: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f8042: mov    rdi,r14
    0x21f8045: mov    rsi,r15
    0x21f8048: call   1e69f80 <GameCore::Definition::Era_XP1::SetGameEraMaximumTurns(GameCore::Optional<int> const&)@plt>
    0x21f804d: mov    rax,QWORD PTR [rbx]
    0x21f8050: mov    esi,0x3
    0x21f8055: mov    rdi,rbx
    0x21f8058: call   QWORD PTR [rax+0xd0]
    0x21f805e: cmp    eax,0x5
    0x21f8061: jne    21f807d
    0x21f8063: mov    QWORD PTR [rsp],0x0
    0x21f806b: lea    r15,[rsp+0x8]
    0x21f8070: mov    rsi,rsp
    0x21f8073: mov    rdi,r15
    0x21f8076: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f807b: jmp    21f80a1
    0x21f807d: mov    rax,QWORD PTR [rbx]
    0x21f8080: mov    esi,0x3
    0x21f8085: mov    rdi,rbx
    0x21f8088: call   QWORD PTR [rax+0xf8]
    0x21f808e: mov    DWORD PTR [rsp],eax
    0x21f8091: lea    r15,[rsp+0x8]
    0x21f8096: mov    rsi,rsp
    0x21f8099: mov    rdi,r15
    0x21f809c: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f80a1: mov    rdi,r14
    0x21f80a4: mov    rsi,r15
    0x21f80a7: call   1e01240 <GameCore::Definition::Era_XP1::SetGameEraMinimumTurns(GameCore::Optional<int> const&)@plt>
    0x21f80ac: mov    rax,QWORD PTR [rbx]
    0x21f80af: mov    esi,0x4
    0x21f80b4: mov    rdi,rbx
    0x21f80b7: call   QWORD PTR [rax+0xf8]
    0x21f80bd: mov    rdi,r14
    0x21f80c0: mov    esi,eax
    0x21f80c2: call   1e78130 <GameCore::Definition::Era_XP1::SetLiberatedEnvoys(int)@plt>
    0x21f80c7: mov    rax,r14
    0x21f80ca: add    rsp,0x10
    0x21f80ce: pop    rbx
    0x21f80cf: pop    r14
    0x21f80d1: pop    r15
    0x21f80d3: ret
    0x21f80d4: mov    rbx,rax
    0x21f80d7: mov    rdi,r14
    0x21f80da: call   1e79f60 <operator delete(void*)@plt>
    0x21f80df: mov    rdi,rbx
    0x21f80e2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f7f80);
}

// XP2 pending 0x21f80f0
const char * Era_XP1CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f80f0: lea    rax,[rip+0xc4271b]        # 2e3a812 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4bf2>
    0x21f80f7: ret
    */
    xp2::unimplemented(0x21f80f0);
}

// XP2 pending 0x21f8100
const char * Era_XP1CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f8100: lea    rax,[rip+0xc42729]        # 2e3a830 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4c10>
    0x21f8107: ret
    */
    xp2::unimplemented(0x21f8100);
}

} // namespace xp2::GameCore::Definition
