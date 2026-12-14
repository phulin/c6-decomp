#include "xp2/GameCore/Definition/BoostHandlerCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ec330
GameCore::Definition::BoostHandler * BoostHandlerCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ec330: push   r14
    0x21ec332: push   rbx
    0x21ec333: push   rax
    0x21ec334: mov    rbx,rdi
    0x21ec337: mov    edi,0x98
    0x21ec33c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ec341: mov    r14,rax
    0x21ec344: xorps  xmm0,xmm0
    0x21ec347: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21ec34f: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21ec354: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21ec359: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21ec35e: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21ec363: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21ec368: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21ec36d: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21ec372: movaps XMMWORD PTR [r14],xmm0
    0x21ec376: mov    QWORD PTR [r14+0x90],0x0
    0x21ec381: mov    rdi,r14
    0x21ec384: call   1e7c740 <GameCore::Definition::BoostHandler::BoostHandler()@plt>
    0x21ec389: mov    rax,QWORD PTR [rbx]
    0x21ec38c: xor    esi,esi
    0x21ec38e: mov    rdi,rbx
    0x21ec391: call   QWORD PTR [rax+0xf8]
    0x21ec397: mov    rdi,r14
    0x21ec39a: mov    esi,eax
    0x21ec39c: call   1e2a9c0 <GameCore::Definition::BoostHandler::SetDatabaseRowId(int)@plt>
    0x21ec3a1: mov    rax,QWORD PTR [rbx]
    0x21ec3a4: mov    esi,0x1
    0x21ec3a9: mov    rdi,rbx
    0x21ec3ac: call   QWORD PTR [rax+0xd0]
    0x21ec3b2: cmp    eax,0x5
    0x21ec3b5: jne    21ec3be
    0x21ec3b7: xor    esi,esi
    0x21ec3b9: mov    rdi,r14
    0x21ec3bc: jmp    21ec3d5
    0x21ec3be: mov    rax,QWORD PTR [rbx]
    0x21ec3c1: mov    esi,0x1
    0x21ec3c6: mov    rdi,rbx
    0x21ec3c9: call   QWORD PTR [rax+0xe8]
    0x21ec3cf: mov    rdi,r14
    0x21ec3d2: mov    rsi,rax
    0x21ec3d5: call   1e680f0 <GameCore::Definition::BoostHandler::SetBehaviorTree(char const*)@plt>
    0x21ec3da: mov    rax,QWORD PTR [rbx]
    0x21ec3dd: mov    esi,0x2
    0x21ec3e2: mov    rdi,rbx
    0x21ec3e5: call   QWORD PTR [rax+0xd0]
    0x21ec3eb: cmp    eax,0x5
    0x21ec3ee: jne    21ec3f7
    0x21ec3f0: xor    esi,esi
    0x21ec3f2: mov    rdi,r14
    0x21ec3f5: jmp    21ec40e
    0x21ec3f7: mov    rax,QWORD PTR [rbx]
    0x21ec3fa: mov    esi,0x2
    0x21ec3ff: mov    rdi,rbx
    0x21ec402: call   QWORD PTR [rax+0xe8]
    0x21ec408: mov    rdi,r14
    0x21ec40b: mov    rsi,rax
    0x21ec40e: call   1e39fd0 <GameCore::Definition::BoostHandler::SetHandlerId(char const*)@plt>
    0x21ec413: mov    rax,QWORD PTR [rbx]
    0x21ec416: mov    esi,0x3
    0x21ec41b: mov    rdi,rbx
    0x21ec41e: call   QWORD PTR [rax+0xd0]
    0x21ec424: cmp    eax,0x5
    0x21ec427: jne    21ec430
    0x21ec429: xor    esi,esi
    0x21ec42b: mov    rdi,r14
    0x21ec42e: jmp    21ec447
    0x21ec430: mov    rax,QWORD PTR [rbx]
    0x21ec433: mov    esi,0x3
    0x21ec438: mov    rdi,rbx
    0x21ec43b: call   QWORD PTR [rax+0xe8]
    0x21ec441: mov    rdi,r14
    0x21ec444: mov    rsi,rax
    0x21ec447: call   1f851c0 <GameCore::Definition::BoostHandler::SetLuaScript(char const*)@plt>
    0x21ec44c: mov    rax,QWORD PTR [rbx]
    0x21ec44f: mov    esi,0x4
    0x21ec454: mov    rdi,rbx
    0x21ec457: call   QWORD PTR [rax+0xd0]
    0x21ec45d: cmp    eax,0x5
    0x21ec460: jne    21ec469
    0x21ec462: xor    esi,esi
    0x21ec464: mov    rdi,r14
    0x21ec467: jmp    21ec480
    0x21ec469: mov    rax,QWORD PTR [rbx]
    0x21ec46c: mov    esi,0x4
    0x21ec471: mov    rdi,rbx
    0x21ec474: call   QWORD PTR [rax+0xe8]
    0x21ec47a: mov    rdi,r14
    0x21ec47d: mov    rsi,rax
    0x21ec480: call   1ea3410 <GameCore::Definition::BoostHandler::SetOperationName(char const*)@plt>
    0x21ec485: mov    rax,QWORD PTR [rbx]
    0x21ec488: mov    esi,0x5
    0x21ec48d: mov    rdi,rbx
    0x21ec490: call   QWORD PTR [rax+0xe8]
    0x21ec496: mov    rdi,r14
    0x21ec499: mov    rsi,rax
    0x21ec49c: call   1e06230 <GameCore::Definition::BoostHandler::SetTechBoostType(char const*)@plt>
    0x21ec4a1: mov    rax,QWORD PTR [rbx]
    0x21ec4a4: mov    esi,0x6
    0x21ec4a9: mov    rdi,rbx
    0x21ec4ac: call   QWORD PTR [rax+0xd0]
    0x21ec4b2: cmp    eax,0x5
    0x21ec4b5: jne    21ec4be
    0x21ec4b7: xor    esi,esi
    0x21ec4b9: mov    rdi,r14
    0x21ec4bc: jmp    21ec4d5
    0x21ec4be: mov    rax,QWORD PTR [rbx]
    0x21ec4c1: mov    esi,0x6
    0x21ec4c6: mov    rdi,rbx
    0x21ec4c9: call   QWORD PTR [rax+0xe8]
    0x21ec4cf: mov    rdi,r14
    0x21ec4d2: mov    rsi,rax
    0x21ec4d5: call   1ebef00 <GameCore::Definition::BoostHandler::SetUniquenessTag(char const*)@plt>
    0x21ec4da: mov    rax,QWORD PTR [rbx]
    0x21ec4dd: mov    esi,0x7
    0x21ec4e2: mov    rdi,rbx
    0x21ec4e5: call   QWORD PTR [rax+0xd0]
    0x21ec4eb: cmp    eax,0x5
    0x21ec4ee: jne    21ec4f7
    0x21ec4f0: xor    esi,esi
    0x21ec4f2: mov    rdi,r14
    0x21ec4f5: jmp    21ec50e
    0x21ec4f7: mov    rax,QWORD PTR [rbx]
    0x21ec4fa: mov    esi,0x7
    0x21ec4ff: mov    rdi,rbx
    0x21ec502: call   QWORD PTR [rax+0xe8]
    0x21ec508: mov    rdi,r14
    0x21ec50b: mov    rsi,rax
    0x21ec50e: call   1e04870 <GameCore::Definition::BoostHandler::SetWinnowFunction(char const*)@plt>
    0x21ec513: mov    rax,r14
    0x21ec516: add    rsp,0x8
    0x21ec51a: pop    rbx
    0x21ec51b: pop    r14
    0x21ec51d: ret
    0x21ec51e: mov    rbx,rax
    0x21ec521: mov    rdi,r14
    0x21ec524: call   1e79f60 <operator delete(void*)@plt>
    0x21ec529: mov    rdi,rbx
    0x21ec52c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ec330);
}

// XP2 pending 0x21ec540
const char * BoostHandlerCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ec540: lea    rax,[rip+0xc4aa58]        # 2e36f9f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x137f>
    0x21ec547: ret
    */
    xp2::unimplemented(0x21ec540);
}

// XP2 pending 0x21ec550
const char * BoostHandlerCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ec550: lea    rax,[rip+0xc4aa6b]        # 2e36fc2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13a2>
    0x21ec557: ret
    */
    xp2::unimplemented(0x21ec550);
}

} // namespace xp2::GameCore::Definition
