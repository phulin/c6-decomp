#include "xp2/GameCore/Definition/GreatWorkCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fd6c0
GameCore::Definition::GreatWork * GreatWorkCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fd6c0: push   r14
    0x21fd6c2: push   rbx
    0x21fd6c3: push   rax
    0x21fd6c4: mov    r14,rdi
    0x21fd6c7: mov    edi,0xd8
    0x21fd6cc: call   1e72570 <operator new(unsigned long)@plt>
    0x21fd6d1: mov    rbx,rax
    0x21fd6d4: xorps  xmm0,xmm0
    0x21fd6d7: movaps XMMWORD PTR [rbx+0xc0],xmm0
    0x21fd6de: movaps XMMWORD PTR [rbx+0xb0],xmm0
    0x21fd6e5: movaps XMMWORD PTR [rbx+0xa0],xmm0
    0x21fd6ec: movaps XMMWORD PTR [rbx+0x90],xmm0
    0x21fd6f3: movaps XMMWORD PTR [rbx+0x80],xmm0
    0x21fd6fa: movaps XMMWORD PTR [rbx+0x70],xmm0
    0x21fd6fe: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x21fd702: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x21fd706: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21fd70a: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fd70e: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fd712: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fd716: movaps XMMWORD PTR [rbx],xmm0
    0x21fd719: mov    QWORD PTR [rbx+0xd0],0x0
    0x21fd724: mov    rdi,rbx
    0x21fd727: call   1e9e2a0 <GameCore::Definition::GreatWork::GreatWork()@plt>
    0x21fd72c: mov    rax,QWORD PTR [r14]
    0x21fd72f: xor    esi,esi
    0x21fd731: mov    rdi,r14
    0x21fd734: call   QWORD PTR [rax+0xf8]
    0x21fd73a: mov    rdi,rbx
    0x21fd73d: mov    esi,eax
    0x21fd73f: call   1e3e6c0 <GameCore::Definition::GreatWork::SetDatabaseRowId(int)@plt>
    0x21fd744: mov    rax,QWORD PTR [r14]
    0x21fd747: mov    esi,0x1
    0x21fd74c: mov    rdi,r14
    0x21fd74f: call   QWORD PTR [rax+0xd0]
    0x21fd755: cmp    eax,0x5
    0x21fd758: jne    21fd761
    0x21fd75a: xor    esi,esi
    0x21fd75c: mov    rdi,rbx
    0x21fd75f: jmp    21fd778
    0x21fd761: mov    rax,QWORD PTR [r14]
    0x21fd764: mov    esi,0x1
    0x21fd769: mov    rdi,r14
    0x21fd76c: call   QWORD PTR [rax+0xe8]
    0x21fd772: mov    rdi,rbx
    0x21fd775: mov    rsi,rax
    0x21fd778: call   1e42bd0 <GameCore::Definition::GreatWork::SetAudio(char const*)@plt>
    0x21fd77d: mov    rax,QWORD PTR [r14]
    0x21fd780: mov    esi,0x2
    0x21fd785: mov    rdi,r14
    0x21fd788: call   QWORD PTR [rax+0xd0]
    0x21fd78e: cmp    eax,0x5
    0x21fd791: jne    21fd79a
    0x21fd793: xor    esi,esi
    0x21fd795: mov    rdi,rbx
    0x21fd798: jmp    21fd7b1
    0x21fd79a: mov    rax,QWORD PTR [r14]
    0x21fd79d: mov    esi,0x2
    0x21fd7a2: mov    rdi,r14
    0x21fd7a5: call   QWORD PTR [rax+0xe8]
    0x21fd7ab: mov    rdi,rbx
    0x21fd7ae: mov    rsi,rax
    0x21fd7b1: call   1efdda0 <GameCore::Definition::GreatWork::SetEraType(char const*)@plt>
    0x21fd7b6: mov    rax,QWORD PTR [r14]
    0x21fd7b9: mov    esi,0x3
    0x21fd7be: mov    rdi,r14
    0x21fd7c1: call   QWORD PTR [rax+0xd0]
    0x21fd7c7: cmp    eax,0x5
    0x21fd7ca: jne    21fd7d3
    0x21fd7cc: xor    esi,esi
    0x21fd7ce: mov    rdi,rbx
    0x21fd7d1: jmp    21fd7ea
    0x21fd7d3: mov    rax,QWORD PTR [r14]
    0x21fd7d6: mov    esi,0x3
    0x21fd7db: mov    rdi,r14
    0x21fd7de: call   QWORD PTR [rax+0xe8]
    0x21fd7e4: mov    rdi,rbx
    0x21fd7e7: mov    rsi,rax
    0x21fd7ea: call   1f54ce0 <GameCore::Definition::GreatWork::SetGreatPersonIndividualType(char const*)@plt>
    0x21fd7ef: mov    rax,QWORD PTR [r14]
    0x21fd7f2: mov    esi,0x4
    0x21fd7f7: mov    rdi,r14
    0x21fd7fa: call   QWORD PTR [rax+0xe8]
    0x21fd800: mov    rdi,rbx
    0x21fd803: mov    rsi,rax
    0x21fd806: call   1f499a0 <GameCore::Definition::GreatWork::SetGreatWorkObjectType(char const*)@plt>
    0x21fd80b: mov    rax,QWORD PTR [r14]
    0x21fd80e: mov    esi,0x5
    0x21fd813: mov    rdi,r14
    0x21fd816: call   QWORD PTR [rax+0xe8]
    0x21fd81c: mov    rdi,rbx
    0x21fd81f: mov    rsi,rax
    0x21fd822: call   1f08ec0 <GameCore::Definition::GreatWork::SetGreatWorkType(char const*)@plt>
    0x21fd827: mov    rax,QWORD PTR [r14]
    0x21fd82a: mov    esi,0x6
    0x21fd82f: mov    rdi,r14
    0x21fd832: call   QWORD PTR [rax+0xd0]
    0x21fd838: cmp    eax,0x5
    0x21fd83b: jne    21fd844
    0x21fd83d: xor    esi,esi
    0x21fd83f: mov    rdi,rbx
    0x21fd842: jmp    21fd85b
    0x21fd844: mov    rax,QWORD PTR [r14]
    0x21fd847: mov    esi,0x6
    0x21fd84c: mov    rdi,r14
    0x21fd84f: call   QWORD PTR [rax+0xe8]
    0x21fd855: mov    rdi,rbx
    0x21fd858: mov    rsi,rax
    0x21fd85b: call   1ea1140 <GameCore::Definition::GreatWork::SetImage(char const*)@plt>
    0x21fd860: mov    rax,QWORD PTR [r14]
    0x21fd863: mov    esi,0x7
    0x21fd868: mov    rdi,r14
    0x21fd86b: call   QWORD PTR [rax+0xe8]
    0x21fd871: mov    rdi,rbx
    0x21fd874: mov    rsi,rax
    0x21fd877: call   1e9d960 <GameCore::Definition::GreatWork::SetName(char const*)@plt>
    0x21fd87c: mov    rax,QWORD PTR [r14]
    0x21fd87f: mov    esi,0x8
    0x21fd884: mov    rdi,r14
    0x21fd887: call   QWORD PTR [rax+0xd0]
    0x21fd88d: cmp    eax,0x5
    0x21fd890: jne    21fd899
    0x21fd892: xor    esi,esi
    0x21fd894: mov    rdi,rbx
    0x21fd897: jmp    21fd8b0
    0x21fd899: mov    rax,QWORD PTR [r14]
    0x21fd89c: mov    esi,0x8
    0x21fd8a1: mov    rdi,r14
    0x21fd8a4: call   QWORD PTR [rax+0xe8]
    0x21fd8aa: mov    rdi,rbx
    0x21fd8ad: mov    rsi,rax
    0x21fd8b0: call   1ec2b30 <GameCore::Definition::GreatWork::SetQuote(char const*)@plt>
    0x21fd8b5: mov    rax,QWORD PTR [r14]
    0x21fd8b8: mov    esi,0x9
    0x21fd8bd: mov    rdi,r14
    0x21fd8c0: call   QWORD PTR [rax+0xf8]
    0x21fd8c6: mov    rdi,rbx
    0x21fd8c9: mov    esi,eax
    0x21fd8cb: call   1e16c10 <GameCore::Definition::GreatWork::SetTourism(int)@plt>
    0x21fd8d0: mov    rax,rbx
    0x21fd8d3: add    rsp,0x8
    0x21fd8d7: pop    rbx
    0x21fd8d8: pop    r14
    0x21fd8da: ret
    0x21fd8db: mov    r14,rax
    0x21fd8de: mov    rdi,rbx
    0x21fd8e1: call   1e79f60 <operator delete(void*)@plt>
    0x21fd8e6: mov    rdi,r14
    0x21fd8e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fd6c0);
}

// XP2 pending 0x21fd8f0
const char * GreatWorkCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fd8f0: lea    rax,[rip+0xc3ecc4]        # 2e3c5bb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x699b>
    0x21fd8f7: ret
    */
    xp2::unimplemented(0x21fd8f0);
}

// XP2 pending 0x21fd900
const char * GreatWorkCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fd900: lea    rax,[rip+0xc3ecd4]        # 2e3c5db <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x69bb>
    0x21fd907: ret
    */
    xp2::unimplemented(0x21fd900);
}

} // namespace xp2::GameCore::Definition
