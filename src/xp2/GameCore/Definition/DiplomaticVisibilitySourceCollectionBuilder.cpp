#include "xp2/GameCore/Definition/DiplomaticVisibilitySourceCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f4180
GameCore::Definition::DiplomaticVisibilitySource * DiplomaticVisibilitySourceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f4180: push   r14
    0x21f4182: push   rbx
    0x21f4183: push   rax
    0x21f4184: mov    rbx,rdi
    0x21f4187: mov    edi,0x90
    0x21f418c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f4191: mov    r14,rax
    0x21f4194: xorps  xmm0,xmm0
    0x21f4197: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21f419f: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21f41a4: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21f41a9: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f41ae: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f41b3: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f41b8: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f41bd: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f41c2: movaps XMMWORD PTR [r14],xmm0
    0x21f41c6: mov    rdi,r14
    0x21f41c9: call   1e9f040 <GameCore::Definition::DiplomaticVisibilitySource::DiplomaticVisibilitySource()@plt>
    0x21f41ce: mov    rax,QWORD PTR [rbx]
    0x21f41d1: xor    esi,esi
    0x21f41d3: mov    rdi,rbx
    0x21f41d6: call   QWORD PTR [rax+0xf8]
    0x21f41dc: mov    rdi,r14
    0x21f41df: mov    esi,eax
    0x21f41e1: call   1edee90 <GameCore::Definition::DiplomaticVisibilitySource::SetDatabaseRowId(int)@plt>
    0x21f41e6: mov    rax,QWORD PTR [rbx]
    0x21f41e9: mov    esi,0x1
    0x21f41ee: mov    rdi,rbx
    0x21f41f1: call   QWORD PTR [rax+0xe8]
    0x21f41f7: mov    rdi,r14
    0x21f41fa: mov    rsi,rax
    0x21f41fd: call   1f28880 <GameCore::Definition::DiplomaticVisibilitySource::SetActionDescription(char const*)@plt>
    0x21f4202: mov    rax,QWORD PTR [rbx]
    0x21f4205: mov    esi,0x2
    0x21f420a: mov    rdi,rbx
    0x21f420d: call   QWORD PTR [rax+0xf0]
    0x21f4213: movzx  esi,al
    0x21f4216: mov    rdi,r14
    0x21f4219: call   1f6ded0 <GameCore::Definition::DiplomaticVisibilitySource::SetIsAlly(bool)@plt>
    0x21f421e: mov    rax,QWORD PTR [rbx]
    0x21f4221: mov    esi,0x3
    0x21f4226: mov    rdi,rbx
    0x21f4229: call   QWORD PTR [rax+0xf0]
    0x21f422f: movzx  esi,al
    0x21f4232: mov    rdi,r14
    0x21f4235: call   1f0f380 <GameCore::Definition::DiplomaticVisibilitySource::SetIsDelegate(bool)@plt>
    0x21f423a: mov    rax,QWORD PTR [rbx]
    0x21f423d: mov    esi,0x4
    0x21f4242: mov    rdi,rbx
    0x21f4245: call   QWORD PTR [rax+0xe8]
    0x21f424b: mov    rdi,r14
    0x21f424e: mov    rsi,rax
    0x21f4251: call   1f80970 <GameCore::Definition::DiplomaticVisibilitySource::SetDescription(char const*)@plt>
    0x21f4256: mov    rax,QWORD PTR [rbx]
    0x21f4259: mov    esi,0x5
    0x21f425e: mov    rdi,rbx
    0x21f4261: call   QWORD PTR [rax+0xf0]
    0x21f4267: movzx  esi,al
    0x21f426a: mov    rdi,r14
    0x21f426d: call   1e97ce0 <GameCore::Definition::DiplomaticVisibilitySource::SetIsFromCitizen(bool)@plt>
    0x21f4272: mov    rax,QWORD PTR [rbx]
    0x21f4275: mov    esi,0x6
    0x21f427a: mov    rdi,rbx
    0x21f427d: call   QWORD PTR [rax+0xe8]
    0x21f4283: mov    rdi,r14
    0x21f4286: mov    rsi,rax
    0x21f4289: call   1f48900 <GameCore::Definition::DiplomaticVisibilitySource::SetGossipString(char const*)@plt>
    0x21f428e: mov    rax,QWORD PTR [rbx]
    0x21f4291: mov    esi,0x7
    0x21f4296: mov    rdi,rbx
    0x21f4299: call   QWORD PTR [rax+0xd0]
    0x21f429f: cmp    eax,0x5
    0x21f42a2: jne    21f42ab
    0x21f42a4: xor    esi,esi
    0x21f42a6: mov    rdi,r14
    0x21f42a9: jmp    21f42c2
    0x21f42ab: mov    rax,QWORD PTR [rbx]
    0x21f42ae: mov    esi,0x7
    0x21f42b3: mov    rdi,rbx
    0x21f42b6: call   QWORD PTR [rax+0xe8]
    0x21f42bc: mov    rdi,r14
    0x21f42bf: mov    rsi,rax
    0x21f42c2: call   1f9b6f0 <GameCore::Definition::DiplomaticVisibilitySource::SetGreatPersonIndividualType(char const*)@plt>
    0x21f42c7: mov    rax,QWORD PTR [rbx]
    0x21f42ca: mov    esi,0x8
    0x21f42cf: mov    rdi,rbx
    0x21f42d2: call   QWORD PTR [rax+0xf8]
    0x21f42d8: mov    rdi,r14
    0x21f42db: mov    esi,eax
    0x21f42dd: call   1e10d10 <GameCore::Definition::DiplomaticVisibilitySource::SetLevelRequired(int)@plt>
    0x21f42e2: mov    rax,QWORD PTR [rbx]
    0x21f42e5: mov    esi,0x9
    0x21f42ea: mov    rdi,rbx
    0x21f42ed: call   QWORD PTR [rax+0xd0]
    0x21f42f3: cmp    eax,0x5
    0x21f42f6: jne    21f42ff
    0x21f42f8: xor    esi,esi
    0x21f42fa: mov    rdi,r14
    0x21f42fd: jmp    21f4316
    0x21f42ff: mov    rax,QWORD PTR [rbx]
    0x21f4302: mov    esi,0x9
    0x21f4307: mov    rdi,rbx
    0x21f430a: call   QWORD PTR [rax+0xe8]
    0x21f4310: mov    rdi,r14
    0x21f4313: mov    rsi,rax
    0x21f4316: call   1f42380 <GameCore::Definition::DiplomaticVisibilitySource::SetPrereqTech(char const*)@plt>
    0x21f431b: mov    rax,QWORD PTR [rbx]
    0x21f431e: mov    esi,0xa
    0x21f4323: mov    rdi,rbx
    0x21f4326: call   QWORD PTR [rax+0xf0]
    0x21f432c: movzx  esi,al
    0x21f432f: mov    rdi,r14
    0x21f4332: call   1f2c660 <GameCore::Definition::DiplomaticVisibilitySource::SetIsSpy(bool)@plt>
    0x21f4337: mov    rax,QWORD PTR [rbx]
    0x21f433a: mov    esi,0xb
    0x21f433f: mov    rdi,rbx
    0x21f4342: call   QWORD PTR [rax+0xf0]
    0x21f4348: movzx  esi,al
    0x21f434b: mov    rdi,r14
    0x21f434e: call   1e01560 <GameCore::Definition::DiplomaticVisibilitySource::SetIsTrader(bool)@plt>
    0x21f4353: mov    rax,QWORD PTR [rbx]
    0x21f4356: mov    esi,0xc
    0x21f435b: mov    rdi,rbx
    0x21f435e: call   QWORD PTR [rax+0xd0]
    0x21f4364: cmp    eax,0x5
    0x21f4367: jne    21f4370
    0x21f4369: xor    esi,esi
    0x21f436b: mov    rdi,r14
    0x21f436e: jmp    21f4387
    0x21f4370: mov    rax,QWORD PTR [rbx]
    0x21f4373: mov    esi,0xc
    0x21f4378: mov    rdi,rbx
    0x21f437b: call   QWORD PTR [rax+0xe8]
    0x21f4381: mov    rdi,r14
    0x21f4384: mov    rsi,rax
    0x21f4387: call   1f32930 <GameCore::Definition::DiplomaticVisibilitySource::SetTraitType(char const*)@plt>
    0x21f438c: mov    rax,QWORD PTR [rbx]
    0x21f438f: mov    esi,0xd
    0x21f4394: mov    rdi,rbx
    0x21f4397: call   QWORD PTR [rax+0xe8]
    0x21f439d: mov    rdi,r14
    0x21f43a0: mov    rsi,rax
    0x21f43a3: call   1e6e3e0 <GameCore::Definition::DiplomaticVisibilitySource::SetVisibilitySourceType(char const*)@plt>
    0x21f43a8: mov    rax,r14
    0x21f43ab: add    rsp,0x8
    0x21f43af: pop    rbx
    0x21f43b0: pop    r14
    0x21f43b2: ret
    0x21f43b3: mov    rbx,rax
    0x21f43b6: mov    rdi,r14
    0x21f43b9: call   1e79f60 <operator delete(void*)@plt>
    0x21f43be: mov    rdi,rbx
    0x21f43c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f4180);
}

// XP2 pending 0x21f43d0
const char * DiplomaticVisibilitySourceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f43d0: lea    rax,[rip+0xc452aa]        # 2e39681 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3a61>
    0x21f43d7: ret
    */
    xp2::unimplemented(0x21f43d0);
}

// XP2 pending 0x21f43e0
const char * DiplomaticVisibilitySourceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f43e0: lea    rax,[rip+0xc452cb]        # 2e396b2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3a92>
    0x21f43e7: ret
    */
    xp2::unimplemented(0x21f43e0);
}

} // namespace xp2::GameCore::Definition
