#include "xp2/GameCore/Definition/ResourceCorporationCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2215640
GameCore::Definition::ResourceCorporation * ResourceCorporationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2215640: push   r14
    0x2215642: push   rbx
    0x2215643: push   rax
    0x2215644: mov    r14,rdi
    0x2215647: mov    edi,0x48
    0x221564c: call   1e72570 <operator new(unsigned long)@plt>
    0x2215651: mov    rbx,rax
    0x2215654: xorps  xmm0,xmm0
    0x2215657: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221565b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221565f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2215663: movaps XMMWORD PTR [rbx],xmm0
    0x2215666: mov    QWORD PTR [rbx+0x40],0x0
    0x221566e: mov    rdi,rbx
    0x2215671: call   1e3ff70 <GameCore::Definition::ResourceCorporation::ResourceCorporation()@plt>
    0x2215676: mov    rax,QWORD PTR [r14]
    0x2215679: xor    esi,esi
    0x221567b: mov    rdi,r14
    0x221567e: call   QWORD PTR [rax+0xf8]
    0x2215684: mov    rdi,rbx
    0x2215687: mov    esi,eax
    0x2215689: call   1e50690 <GameCore::Definition::ResourceCorporation::SetDatabaseRowId(int)@plt>
    0x221568e: mov    rax,QWORD PTR [r14]
    0x2215691: mov    esi,0x1
    0x2215696: mov    rdi,r14
    0x2215699: call   QWORD PTR [rax+0xd0]
    0x221569f: cmp    eax,0x5
    0x22156a2: jne    22156ab
    0x22156a4: xor    esi,esi
    0x22156a6: mov    rdi,rbx
    0x22156a9: jmp    22156c2
    0x22156ab: mov    rax,QWORD PTR [r14]
    0x22156ae: mov    esi,0x1
    0x22156b3: mov    rdi,r14
    0x22156b6: call   QWORD PTR [rax+0xe8]
    0x22156bc: mov    rdi,rbx
    0x22156bf: mov    rsi,rax
    0x22156c2: call   1f343a0 <GameCore::Definition::ResourceCorporation::SetResourceEffect(char const*)@plt>
    0x22156c7: mov    rax,QWORD PTR [r14]
    0x22156ca: mov    esi,0x2
    0x22156cf: mov    rdi,r14
    0x22156d2: call   QWORD PTR [rax+0xd0]
    0x22156d8: cmp    eax,0x5
    0x22156db: jne    22156e4
    0x22156dd: xor    esi,esi
    0x22156df: mov    rdi,rbx
    0x22156e2: jmp    22156fb
    0x22156e4: mov    rax,QWORD PTR [r14]
    0x22156e7: mov    esi,0x2
    0x22156ec: mov    rdi,r14
    0x22156ef: call   QWORD PTR [rax+0xe8]
    0x22156f5: mov    rdi,rbx
    0x22156f8: mov    rsi,rax
    0x22156fb: call   1e99fa0 <GameCore::Definition::ResourceCorporation::SetResourceEffectTExt(char const*)@plt>
    0x2215700: mov    rax,QWORD PTR [r14]
    0x2215703: mov    esi,0x3
    0x2215708: mov    rdi,r14
    0x221570b: call   QWORD PTR [rax+0xe8]
    0x2215711: mov    rdi,rbx
    0x2215714: mov    rsi,rax
    0x2215717: call   1fa4900 <GameCore::Definition::ResourceCorporation::SetResourceType(char const*)@plt>
    0x221571c: mov    rax,rbx
    0x221571f: add    rsp,0x8
    0x2215723: pop    rbx
    0x2215724: pop    r14
    0x2215726: ret
    0x2215727: mov    r14,rax
    0x221572a: mov    rdi,rbx
    0x221572d: call   1e79f60 <operator delete(void*)@plt>
    0x2215732: mov    rdi,r14
    0x2215735: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2215640);
}

// XP2 pending 0x2215740
const char * ResourceCorporationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2215740: lea    rax,[rip+0xc2b1ab]        # 2e408f2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xacd2>
    0x2215747: ret
    */
    xp2::unimplemented(0x2215740);
}

// XP2 pending 0x2215750
const char * ResourceCorporationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2215750: lea    rax,[rip+0xc2b1c5]        # 2e4091c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xacfc>
    0x2215757: ret
    */
    xp2::unimplemented(0x2215750);
}

} // namespace xp2::GameCore::Definition
