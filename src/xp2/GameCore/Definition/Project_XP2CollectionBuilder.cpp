#include "xp2/GameCore/Definition/Project_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2207160
GameCore::Definition::Project_XP2 * Project_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2207160: push   r15
    0x2207162: push   r14
    0x2207164: push   rbx
    0x2207165: sub    rsp,0x10
    0x2207169: mov    rbx,rdi
    0x220716c: mov    edi,0xa8
    0x2207171: call   1e72570 <operator new(unsigned long)@plt>
    0x2207176: mov    r14,rax
    0x2207179: xorps  xmm0,xmm0
    0x220717c: movaps XMMWORD PTR [r14+0x90],xmm0
    0x2207184: movaps XMMWORD PTR [r14+0x80],xmm0
    0x220718c: movaps XMMWORD PTR [r14+0x70],xmm0
    0x2207191: movaps XMMWORD PTR [r14+0x60],xmm0
    0x2207196: movaps XMMWORD PTR [r14+0x50],xmm0
    0x220719b: movaps XMMWORD PTR [r14+0x40],xmm0
    0x22071a0: movaps XMMWORD PTR [r14+0x30],xmm0
    0x22071a5: movaps XMMWORD PTR [r14+0x20],xmm0
    0x22071aa: movaps XMMWORD PTR [r14+0x10],xmm0
    0x22071af: movaps XMMWORD PTR [r14],xmm0
    0x22071b3: mov    QWORD PTR [r14+0xa0],0x0
    0x22071be: mov    rdi,r14
    0x22071c1: call   1e68400 <GameCore::Definition::Project_XP2::Project_XP2()@plt>
    0x22071c6: mov    rax,QWORD PTR [rbx]
    0x22071c9: xor    esi,esi
    0x22071cb: mov    rdi,rbx
    0x22071ce: call   QWORD PTR [rax+0xf8]
    0x22071d4: mov    rdi,r14
    0x22071d7: mov    esi,eax
    0x22071d9: call   1e489d0 <GameCore::Definition::Project_XP2::SetDatabaseRowId(int)@plt>
    0x22071de: mov    rax,QWORD PTR [rbx]
    0x22071e1: mov    esi,0x1
    0x22071e6: mov    rdi,rbx
    0x22071e9: call   QWORD PTR [rax+0xd0]
    0x22071ef: cmp    eax,0x5
    0x22071f2: jne    22071fb
    0x22071f4: xor    esi,esi
    0x22071f6: mov    rdi,r14
    0x22071f9: jmp    2207212
    0x22071fb: mov    rax,QWORD PTR [rbx]
    0x22071fe: mov    esi,0x1
    0x2207203: mov    rdi,rbx
    0x2207206: call   QWORD PTR [rax+0xe8]
    0x220720c: mov    rdi,r14
    0x220720f: mov    rsi,rax
    0x2207212: call   1ede340 <GameCore::Definition::Project_XP2::SetCreateBuilding(char const*)@plt>
    0x2207217: mov    rax,QWORD PTR [rbx]
    0x220721a: mov    esi,0x2
    0x220721f: mov    rdi,rbx
    0x2207222: call   QWORD PTR [rax+0xd0]
    0x2207228: cmp    eax,0x5
    0x220722b: jne    2207248
    0x220722d: mov    QWORD PTR [rsp+0x8],0x0
    0x2207236: mov    r15,rsp
    0x2207239: lea    rsi,[rsp+0x8]
    0x220723e: mov    rdi,r15
    0x2207241: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x2207246: jmp    220726c
    0x2207248: mov    rax,QWORD PTR [rbx]
    0x220724b: mov    esi,0x2
    0x2207250: mov    rdi,rbx
    0x2207253: call   QWORD PTR [rax+0xf0]
    0x2207259: mov    BYTE PTR [rsp],al
    0x220725c: lea    r15,[rsp+0x8]
    0x2207261: mov    rsi,rsp
    0x2207264: mov    rdi,r15
    0x2207267: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x220726c: mov    rdi,r14
    0x220726f: mov    rsi,r15
    0x2207272: call   1f3ca50 <GameCore::Definition::Project_XP2::SetIsFullyPoweredWhileActive(GameCore::Optional<bool> const&)@plt>
    0x2207277: mov    rax,QWORD PTR [rbx]
    0x220727a: mov    esi,0x3
    0x220727f: mov    rdi,rbx
    0x2207282: call   QWORD PTR [rax+0xd0]
    0x2207288: cmp    eax,0x5
    0x220728b: jne    22072a7
    0x220728d: mov    QWORD PTR [rsp],0x0
    0x2207295: lea    r15,[rsp+0x8]
    0x220729a: mov    rsi,rsp
    0x220729d: mov    rdi,r15
    0x22072a0: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x22072a5: jmp    22072cb
    0x22072a7: mov    rax,QWORD PTR [rbx]
    0x22072aa: mov    esi,0x3
    0x22072af: mov    rdi,rbx
    0x22072b2: call   QWORD PTR [rax+0xf8]
    0x22072b8: mov    DWORD PTR [rsp],eax
    0x22072bb: lea    r15,[rsp+0x8]
    0x22072c0: mov    rsi,rsp
    0x22072c3: mov    rdi,r15
    0x22072c6: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x22072cb: mov    rdi,r14
    0x22072ce: mov    rsi,r15
    0x22072d1: call   1e7b0c0 <GameCore::Definition::Project_XP2::SetMaxSimultaneousInstances(GameCore::Optional<int> const&)@plt>
    0x22072d6: mov    rax,QWORD PTR [rbx]
    0x22072d9: mov    esi,0x4
    0x22072de: mov    rdi,rbx
    0x22072e1: call   QWORD PTR [rax+0xe8]
    0x22072e7: mov    rdi,r14
    0x22072ea: mov    rsi,rax
    0x22072ed: call   1ef7cc0 <GameCore::Definition::Project_XP2::SetProjectType(char const*)@plt>
    0x22072f2: mov    rax,QWORD PTR [rbx]
    0x22072f5: mov    esi,0x5
    0x22072fa: mov    rdi,rbx
    0x22072fd: call   QWORD PTR [rax+0xf8]
    0x2207303: mov    rdi,r14
    0x2207306: mov    esi,eax
    0x2207308: call   1e26a40 <GameCore::Definition::Project_XP2::SetReligiousPressureModifier(int)@plt>
    0x220730d: mov    rax,QWORD PTR [rbx]
    0x2207310: mov    esi,0x6
    0x2207315: mov    rdi,rbx
    0x2207318: call   QWORD PTR [rax+0xd0]
    0x220731e: cmp    eax,0x5
    0x2207321: jne    220732a
    0x2207323: xor    esi,esi
    0x2207325: mov    rdi,r14
    0x2207328: jmp    2207341
    0x220732a: mov    rax,QWORD PTR [rbx]
    0x220732d: mov    esi,0x6
    0x2207332: mov    rdi,rbx
    0x2207335: call   QWORD PTR [rax+0xe8]
    0x220733b: mov    rdi,r14
    0x220733e: mov    rsi,rax
    0x2207341: call   1e7ff20 <GameCore::Definition::Project_XP2::SetRequiredBuilding(char const*)@plt>
    0x2207346: mov    rax,QWORD PTR [rbx]
    0x2207349: mov    esi,0x7
    0x220734e: mov    rdi,rbx
    0x2207351: call   QWORD PTR [rax+0xf8]
    0x2207357: mov    rdi,r14
    0x220735a: mov    esi,eax
    0x220735c: call   1e2eb70 <GameCore::Definition::Project_XP2::SetRequiredPowerWhileActive(int)@plt>
    0x2207361: mov    rax,QWORD PTR [rbx]
    0x2207364: mov    esi,0x8
    0x2207369: mov    rdi,rbx
    0x220736c: call   QWORD PTR [rax+0xf0]
    0x2207372: movzx  esi,al
    0x2207375: mov    rdi,r14
    0x2207378: call   1e76990 <GameCore::Definition::Project_XP2::SetIsUnlocksFromEffect(bool)@plt>
    0x220737d: mov    rax,r14
    0x2207380: add    rsp,0x10
    0x2207384: pop    rbx
    0x2207385: pop    r14
    0x2207387: pop    r15
    0x2207389: ret
    0x220738a: mov    rbx,rax
    0x220738d: mov    rdi,r14
    0x2207390: call   1e79f60 <operator delete(void*)@plt>
    0x2207395: mov    rdi,rbx
    0x2207398: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2207160);
}

// XP2 pending 0x22073a0
const char * Project_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22073a0: lea    rax,[rip+0xc38255]        # 2e3f5fc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x99dc>
    0x22073a7: ret
    */
    xp2::unimplemented(0x22073a0);
}

// XP2 pending 0x22073b0
const char * Project_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22073b0: lea    rax,[rip+0xc38267]        # 2e3f61e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x99fe>
    0x22073b7: ret
    */
    xp2::unimplemented(0x22073b0);
}

} // namespace xp2::GameCore::Definition
