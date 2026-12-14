#include "xp2/GameCore/Definition/SecretSocietyCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22178b0
GameCore::Definition::SecretSociety * SecretSocietyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22178b0: push   r14
    0x22178b2: push   rbx
    0x22178b3: push   rax
    0x22178b4: mov    rbx,rdi
    0x22178b7: mov    edi,0x80
    0x22178bc: call   1e72570 <operator new(unsigned long)@plt>
    0x22178c1: mov    r14,rax
    0x22178c4: xorps  xmm0,xmm0
    0x22178c7: movaps XMMWORD PTR [r14+0x70],xmm0
    0x22178cc: movaps XMMWORD PTR [r14+0x60],xmm0
    0x22178d1: movaps XMMWORD PTR [r14+0x50],xmm0
    0x22178d6: movaps XMMWORD PTR [r14+0x40],xmm0
    0x22178db: movaps XMMWORD PTR [r14+0x30],xmm0
    0x22178e0: movaps XMMWORD PTR [r14+0x20],xmm0
    0x22178e5: movaps XMMWORD PTR [r14+0x10],xmm0
    0x22178ea: movaps XMMWORD PTR [r14],xmm0
    0x22178ee: mov    rdi,r14
    0x22178f1: call   1ea6000 <GameCore::Definition::SecretSociety::SecretSociety()@plt>
    0x22178f6: mov    rax,QWORD PTR [rbx]
    0x22178f9: xor    esi,esi
    0x22178fb: mov    rdi,rbx
    0x22178fe: call   QWORD PTR [rax+0xf8]
    0x2217904: mov    rdi,r14
    0x2217907: mov    esi,eax
    0x2217909: call   1ec3b90 <GameCore::Definition::SecretSociety::SetDatabaseRowId(int)@plt>
    0x221790e: mov    rax,QWORD PTR [rbx]
    0x2217911: mov    esi,0x1
    0x2217916: mov    rdi,rbx
    0x2217919: call   QWORD PTR [rax+0xe8]
    0x221791f: mov    rdi,r14
    0x2217922: mov    rsi,rax
    0x2217925: call   1fb63b0 <GameCore::Definition::SecretSociety::SetDescription(char const*)@plt>
    0x221792a: mov    rax,QWORD PTR [rbx]
    0x221792d: mov    esi,0x2
    0x2217932: mov    rdi,rbx
    0x2217935: call   QWORD PTR [rax+0xf8]
    0x221793b: mov    rdi,r14
    0x221793e: mov    esi,eax
    0x2217940: call   1f34570 <GameCore::Definition::SecretSociety::SetDiscoverAtBarbarianCampBaseChance(int)@plt>
    0x2217945: mov    rax,QWORD PTR [rbx]
    0x2217948: mov    esi,0x3
    0x221794d: mov    rdi,rbx
    0x2217950: call   QWORD PTR [rax+0xf8]
    0x2217956: mov    rdi,r14
    0x2217959: mov    esi,eax
    0x221795b: call   1f901a0 <GameCore::Definition::SecretSociety::SetDiscoverAtCityStateBaseChance(int)@plt>
    0x2217960: mov    rax,QWORD PTR [rbx]
    0x2217963: mov    esi,0x4
    0x2217968: mov    rdi,rbx
    0x221796b: call   QWORD PTR [rax+0xf8]
    0x2217971: mov    rdi,r14
    0x2217974: mov    esi,eax
    0x2217976: call   1f222d0 <GameCore::Definition::SecretSociety::SetDiscoverAtGoodyHutBaseChance(int)@plt>
    0x221797b: mov    rax,QWORD PTR [rbx]
    0x221797e: mov    esi,0x5
    0x2217983: mov    rdi,rbx
    0x2217986: call   QWORD PTR [rax+0xf8]
    0x221798c: mov    rdi,r14
    0x221798f: mov    esi,eax
    0x2217991: call   1e1abc0 <GameCore::Definition::SecretSociety::SetDiscoverAtNaturalWonderBaseChance(int)@plt>
    0x2217996: mov    rax,QWORD PTR [rbx]
    0x2217999: mov    esi,0x6
    0x221799e: mov    rdi,rbx
    0x22179a1: call   QWORD PTR [rax+0xe8]
    0x22179a7: mov    rdi,r14
    0x22179aa: mov    rsi,rax
    0x22179ad: call   1e3d930 <GameCore::Definition::SecretSociety::SetDiscoveryText(char const*)@plt>
    0x22179b2: mov    rax,QWORD PTR [rbx]
    0x22179b5: mov    esi,0x7
    0x22179ba: mov    rdi,rbx
    0x22179bd: call   QWORD PTR [rax+0xd0]
    0x22179c3: cmp    eax,0x5
    0x22179c6: jne    22179cf
    0x22179c8: xor    esi,esi
    0x22179ca: mov    rdi,r14
    0x22179cd: jmp    22179e6
    0x22179cf: mov    rax,QWORD PTR [rbx]
    0x22179d2: mov    esi,0x7
    0x22179d7: mov    rdi,rbx
    0x22179da: call   QWORD PTR [rax+0xe8]
    0x22179e0: mov    rdi,r14
    0x22179e3: mov    rsi,rax
    0x22179e6: call   1e8b410 <GameCore::Definition::SecretSociety::SetGovernorType(char const*)@plt>
    0x22179eb: mov    rax,QWORD PTR [rbx]
    0x22179ee: mov    esi,0x8
    0x22179f3: mov    rdi,rbx
    0x22179f6: call   QWORD PTR [rax+0xe8]
    0x22179fc: mov    rdi,r14
    0x22179ff: mov    rsi,rax
    0x2217a02: call   1e98730 <GameCore::Definition::SecretSociety::SetIconString(char const*)@plt>
    0x2217a07: mov    rax,QWORD PTR [rbx]
    0x2217a0a: mov    esi,0x9
    0x2217a0f: mov    rdi,rbx
    0x2217a12: call   QWORD PTR [rax+0xe8]
    0x2217a18: mov    rdi,r14
    0x2217a1b: mov    rsi,rax
    0x2217a1e: call   1ec0690 <GameCore::Definition::SecretSociety::SetMembershipText(char const*)@plt>
    0x2217a23: mov    rax,QWORD PTR [rbx]
    0x2217a26: mov    esi,0xa
    0x2217a2b: mov    rdi,rbx
    0x2217a2e: call   QWORD PTR [rax+0xe8]
    0x2217a34: mov    rdi,r14
    0x2217a37: mov    rsi,rax
    0x2217a3a: call   1f43800 <GameCore::Definition::SecretSociety::SetName(char const*)@plt>
    0x2217a3f: mov    rax,QWORD PTR [rbx]
    0x2217a42: mov    esi,0xb
    0x2217a47: mov    rdi,rbx
    0x2217a4a: call   QWORD PTR [rax+0xe8]
    0x2217a50: mov    rdi,r14
    0x2217a53: mov    rsi,rax
    0x2217a56: call   1eb82a0 <GameCore::Definition::SecretSociety::SetSecretSocietyType(char const*)@plt>
    0x2217a5b: mov    rax,QWORD PTR [rbx]
    0x2217a5e: mov    esi,0xc
    0x2217a63: mov    rdi,rbx
    0x2217a66: call   QWORD PTR [rax+0xe8]
    0x2217a6c: mov    rdi,r14
    0x2217a6f: mov    rsi,rax
    0x2217a72: call   1f3b420 <GameCore::Definition::SecretSociety::SetSmallIcon(char const*)@plt>
    0x2217a77: mov    rax,r14
    0x2217a7a: add    rsp,0x8
    0x2217a7e: pop    rbx
    0x2217a7f: pop    r14
    0x2217a81: ret
    0x2217a82: mov    rbx,rax
    0x2217a85: mov    rdi,r14
    0x2217a88: call   1e79f60 <operator delete(void*)@plt>
    0x2217a8d: mov    rdi,rbx
    0x2217a90: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22178b0);
}

// XP2 pending 0x2217aa0
const char * SecretSocietyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2217aa0: lea    rax,[rip+0xc29a3e]        # 2e414e5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb8c5>
    0x2217aa7: ret
    */
    xp2::unimplemented(0x2217aa0);
}

// XP2 pending 0x2217ab0
const char * SecretSocietyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2217ab0: lea    rax,[rip+0xc29a53]        # 2e4150a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb8ea>
    0x2217ab7: ret
    */
    xp2::unimplemented(0x2217ab0);
}

} // namespace xp2::GameCore::Definition
