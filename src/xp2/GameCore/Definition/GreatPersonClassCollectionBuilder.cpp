#include "xp2/GameCore/Definition/GreatPersonClassCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fc360
GameCore::Definition::GreatPersonClass * GreatPersonClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fc360: push   r15
    0x21fc362: push   r14
    0x21fc364: push   rbx
    0x21fc365: sub    rsp,0x10
    0x21fc369: mov    rbx,rdi
    0x21fc36c: mov    edi,0xa0
    0x21fc371: call   1e72570 <operator new(unsigned long)@plt>
    0x21fc376: mov    r14,rax
    0x21fc379: xorps  xmm0,xmm0
    0x21fc37c: movaps XMMWORD PTR [r14+0x90],xmm0
    0x21fc384: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21fc38c: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21fc391: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21fc396: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21fc39b: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21fc3a0: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21fc3a5: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21fc3aa: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21fc3af: movaps XMMWORD PTR [r14],xmm0
    0x21fc3b3: mov    rdi,r14
    0x21fc3b6: call   1ea4be0 <GameCore::Definition::GreatPersonClass::GreatPersonClass()@plt>
    0x21fc3bb: mov    rax,QWORD PTR [rbx]
    0x21fc3be: xor    esi,esi
    0x21fc3c0: mov    rdi,rbx
    0x21fc3c3: call   QWORD PTR [rax+0xf8]
    0x21fc3c9: mov    rdi,r14
    0x21fc3cc: mov    esi,eax
    0x21fc3ce: call   1e89ba0 <GameCore::Definition::GreatPersonClass::SetDatabaseRowId(int)@plt>
    0x21fc3d3: mov    rax,QWORD PTR [rbx]
    0x21fc3d6: mov    esi,0x1
    0x21fc3db: mov    rdi,rbx
    0x21fc3de: call   QWORD PTR [rax+0xe8]
    0x21fc3e4: mov    rdi,r14
    0x21fc3e7: mov    rsi,rax
    0x21fc3ea: call   1e13c80 <GameCore::Definition::GreatPersonClass::SetActionIcon(char const*)@plt>
    0x21fc3ef: mov    rax,QWORD PTR [rbx]
    0x21fc3f2: mov    esi,0x2
    0x21fc3f7: mov    rdi,rbx
    0x21fc3fa: call   QWORD PTR [rax+0xf0]
    0x21fc400: movzx  esi,al
    0x21fc403: mov    rdi,r14
    0x21fc406: call   1e45d70 <GameCore::Definition::GreatPersonClass::SetIsAvailableInTimeline(bool)@plt>
    0x21fc40b: mov    rax,QWORD PTR [rbx]
    0x21fc40e: mov    esi,0x3
    0x21fc413: mov    rdi,rbx
    0x21fc416: call   QWORD PTR [rax+0xe8]
    0x21fc41c: mov    rdi,r14
    0x21fc41f: mov    rsi,rax
    0x21fc422: call   1f16700 <GameCore::Definition::GreatPersonClass::SetDistrictType(char const*)@plt>
    0x21fc427: mov    rax,QWORD PTR [rbx]
    0x21fc42a: mov    esi,0x4
    0x21fc42f: mov    rdi,rbx
    0x21fc432: call   QWORD PTR [rax+0xf0]
    0x21fc438: movzx  esi,al
    0x21fc43b: mov    rdi,r14
    0x21fc43e: call   1e36860 <GameCore::Definition::GreatPersonClass::SetIsGenerateDuplicateIndividuals(bool)@plt>
    0x21fc443: mov    rax,QWORD PTR [rbx]
    0x21fc446: mov    esi,0x5
    0x21fc44b: mov    rdi,rbx
    0x21fc44e: call   QWORD PTR [rax+0xe8]
    0x21fc454: mov    rdi,r14
    0x21fc457: mov    rsi,rax
    0x21fc45a: call   1e8dbf0 <GameCore::Definition::GreatPersonClass::SetGreatPersonClassType(char const*)@plt>
    0x21fc45f: mov    rax,QWORD PTR [rbx]
    0x21fc462: mov    esi,0x6
    0x21fc467: mov    rdi,rbx
    0x21fc46a: call   QWORD PTR [rax+0xe8]
    0x21fc470: mov    rdi,r14
    0x21fc473: mov    rsi,rax
    0x21fc476: call   1f78190 <GameCore::Definition::GreatPersonClass::SetIconString(char const*)@plt>
    0x21fc47b: mov    rax,QWORD PTR [rbx]
    0x21fc47e: mov    esi,0x7
    0x21fc483: mov    rdi,rbx
    0x21fc486: call   QWORD PTR [rax+0xd0]
    0x21fc48c: cmp    eax,0x5
    0x21fc48f: jne    21fc4ab
    0x21fc491: mov    QWORD PTR [rsp],0x0
    0x21fc499: lea    r15,[rsp+0x8]
    0x21fc49e: mov    rsi,rsp
    0x21fc4a1: mov    rdi,r15
    0x21fc4a4: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fc4a9: jmp    21fc4cf
    0x21fc4ab: mov    rax,QWORD PTR [rbx]
    0x21fc4ae: mov    esi,0x7
    0x21fc4b3: mov    rdi,rbx
    0x21fc4b6: call   QWORD PTR [rax+0xf8]
    0x21fc4bc: mov    DWORD PTR [rsp],eax
    0x21fc4bf: lea    r15,[rsp+0x8]
    0x21fc4c4: mov    rsi,rsp
    0x21fc4c7: mov    rdi,r15
    0x21fc4ca: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fc4cf: mov    rdi,r14
    0x21fc4d2: mov    rsi,r15
    0x21fc4d5: call   1fa2380 <GameCore::Definition::GreatPersonClass::SetMaxPlayerInstances(GameCore::Optional<int> const&)@plt>
    0x21fc4da: mov    rax,QWORD PTR [rbx]
    0x21fc4dd: mov    esi,0x8
    0x21fc4e2: mov    rdi,rbx
    0x21fc4e5: call   QWORD PTR [rax+0xe8]
    0x21fc4eb: mov    rdi,r14
    0x21fc4ee: mov    rsi,rax
    0x21fc4f1: call   1ecf240 <GameCore::Definition::GreatPersonClass::SetName(char const*)@plt>
    0x21fc4f6: mov    rax,QWORD PTR [rbx]
    0x21fc4f9: mov    esi,0x9
    0x21fc4fe: mov    rdi,rbx
    0x21fc501: call   QWORD PTR [rax+0xd0]
    0x21fc507: cmp    eax,0x5
    0x21fc50a: jne    21fc513
    0x21fc50c: xor    esi,esi
    0x21fc50e: mov    rdi,r14
    0x21fc511: jmp    21fc52a
    0x21fc513: mov    rax,QWORD PTR [rbx]
    0x21fc516: mov    esi,0x9
    0x21fc51b: mov    rdi,rbx
    0x21fc51e: call   QWORD PTR [rax+0xe8]
    0x21fc524: mov    rdi,r14
    0x21fc527: mov    rsi,rax
    0x21fc52a: call   1f9dd40 <GameCore::Definition::GreatPersonClass::SetPseudoYieldType(char const*)@plt>
    0x21fc52f: mov    rax,QWORD PTR [rbx]
    0x21fc532: mov    esi,0xa
    0x21fc537: mov    rdi,rbx
    0x21fc53a: call   QWORD PTR [rax+0xe8]
    0x21fc540: mov    rdi,r14
    0x21fc543: mov    rsi,rax
    0x21fc546: call   1ed1e90 <GameCore::Definition::GreatPersonClass::SetUnitType(char const*)@plt>
    0x21fc54b: mov    rax,r14
    0x21fc54e: add    rsp,0x10
    0x21fc552: pop    rbx
    0x21fc553: pop    r14
    0x21fc555: pop    r15
    0x21fc557: ret
    0x21fc558: mov    rbx,rax
    0x21fc55b: mov    rdi,r14
    0x21fc55e: call   1e79f60 <operator delete(void*)@plt>
    0x21fc563: mov    rdi,rbx
    0x21fc566: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fc360);
}

// XP2 pending 0x21fc570
const char * GreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fc570: lea    rax,[rip+0xc3fa52]        # 2e3bfc9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x63a9>
    0x21fc577: ret
    */
    xp2::unimplemented(0x21fc570);
}

// XP2 pending 0x21fc580
const char * GreatPersonClassCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fc580: lea    rax,[rip+0xc3fa6a]        # 2e3bff1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x63d1>
    0x21fc587: ret
    */
    xp2::unimplemented(0x21fc580);
}

} // namespace xp2::GameCore::Definition
