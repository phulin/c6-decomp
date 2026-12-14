#include "xp2/GameCore/Definition/GossipCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fa7c0
GameCore::Definition::Gossip * GossipCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fa7c0: push   r14
    0x21fa7c2: push   rbx
    0x21fa7c3: push   rax
    0x21fa7c4: mov    rbx,rdi
    0x21fa7c7: mov    edi,0x68
    0x21fa7cc: call   1e72570 <operator new(unsigned long)@plt>
    0x21fa7d1: mov    r14,rax
    0x21fa7d4: xorps  xmm0,xmm0
    0x21fa7d7: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21fa7dc: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21fa7e1: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21fa7e6: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21fa7eb: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21fa7f0: movaps XMMWORD PTR [r14],xmm0
    0x21fa7f4: mov    QWORD PTR [r14+0x60],0x0
    0x21fa7fc: mov    rdi,r14
    0x21fa7ff: call   1f02a10 <GameCore::Definition::Gossip::Gossip()@plt>
    0x21fa804: mov    rax,QWORD PTR [rbx]
    0x21fa807: xor    esi,esi
    0x21fa809: mov    rdi,rbx
    0x21fa80c: call   QWORD PTR [rax+0xf8]
    0x21fa812: mov    rdi,r14
    0x21fa815: mov    esi,eax
    0x21fa817: call   1f59b10 <GameCore::Definition::Gossip::SetDatabaseRowId(int)@plt>
    0x21fa81c: mov    rax,QWORD PTR [rbx]
    0x21fa81f: mov    esi,0x1
    0x21fa824: mov    rdi,rbx
    0x21fa827: call   QWORD PTR [rax+0xd0]
    0x21fa82d: cmp    eax,0x5
    0x21fa830: jne    21fa839
    0x21fa832: xor    esi,esi
    0x21fa834: mov    rdi,r14
    0x21fa837: jmp    21fa850
    0x21fa839: mov    rax,QWORD PTR [rbx]
    0x21fa83c: mov    esi,0x1
    0x21fa841: mov    rdi,rbx
    0x21fa844: call   QWORD PTR [rax+0xe8]
    0x21fa84a: mov    rdi,r14
    0x21fa84d: mov    rsi,rax
    0x21fa850: call   1e7af90 <GameCore::Definition::Gossip::SetDescription(char const*)@plt>
    0x21fa855: mov    rax,QWORD PTR [rbx]
    0x21fa858: mov    esi,0x2
    0x21fa85d: mov    rdi,rbx
    0x21fa860: call   QWORD PTR [rax+0xf8]
    0x21fa866: mov    rdi,r14
    0x21fa869: mov    esi,eax
    0x21fa86b: call   1eacb40 <GameCore::Definition::Gossip::SetErasUntilObsolete(int)@plt>
    0x21fa870: mov    rax,QWORD PTR [rbx]
    0x21fa873: mov    esi,0x3
    0x21fa878: mov    rdi,rbx
    0x21fa87b: call   QWORD PTR [rax+0xf0]
    0x21fa881: movzx  esi,al
    0x21fa884: mov    rdi,r14
    0x21fa887: call   1f70930 <GameCore::Definition::Gossip::SetIsFilter(bool)@plt>
    0x21fa88c: mov    rax,QWORD PTR [rbx]
    0x21fa88f: mov    esi,0x4
    0x21fa894: mov    rdi,rbx
    0x21fa897: call   QWORD PTR [rax+0xe8]
    0x21fa89d: mov    rdi,r14
    0x21fa8a0: mov    rsi,rax
    0x21fa8a3: call   1eabc40 <GameCore::Definition::Gossip::SetGossipType(char const*)@plt>
    0x21fa8a8: mov    rax,QWORD PTR [rbx]
    0x21fa8ab: mov    esi,0x5
    0x21fa8b0: mov    rdi,rbx
    0x21fa8b3: call   QWORD PTR [rax+0xd0]
    0x21fa8b9: cmp    eax,0x5
    0x21fa8bc: jne    21fa8c5
    0x21fa8be: xor    esi,esi
    0x21fa8c0: mov    rdi,r14
    0x21fa8c3: jmp    21fa8dc
    0x21fa8c5: mov    rax,QWORD PTR [rbx]
    0x21fa8c8: mov    esi,0x5
    0x21fa8cd: mov    rdi,rbx
    0x21fa8d0: call   QWORD PTR [rax+0xe8]
    0x21fa8d6: mov    rdi,r14
    0x21fa8d9: mov    rsi,rax
    0x21fa8dc: call   1f940c0 <GameCore::Definition::Gossip::SetGroupType(char const*)@plt>
    0x21fa8e1: mov    rax,QWORD PTR [rbx]
    0x21fa8e4: mov    esi,0x6
    0x21fa8e9: mov    rdi,rbx
    0x21fa8ec: call   QWORD PTR [rax+0xf8]
    0x21fa8f2: mov    rdi,r14
    0x21fa8f5: mov    esi,eax
    0x21fa8f7: call   1eddef0 <GameCore::Definition::Gossip::SetLevelRequired(int)@plt>
    0x21fa8fc: mov    rax,QWORD PTR [rbx]
    0x21fa8ff: mov    esi,0x7
    0x21fa904: mov    rdi,rbx
    0x21fa907: call   QWORD PTR [rax+0xe8]
    0x21fa90d: mov    rdi,r14
    0x21fa910: mov    rsi,rax
    0x21fa913: call   1f18050 <GameCore::Definition::Gossip::SetMessage(char const*)@plt>
    0x21fa918: mov    rax,QWORD PTR [rbx]
    0x21fa91b: mov    esi,0x8
    0x21fa920: mov    rdi,rbx
    0x21fa923: call   QWORD PTR [rax+0xf8]
    0x21fa929: mov    rdi,r14
    0x21fa92c: mov    esi,eax
    0x21fa92e: call   1f75fa0 <GameCore::Definition::Gossip::SetVisibilityLevel(int)@plt>
    0x21fa933: mov    rax,r14
    0x21fa936: add    rsp,0x8
    0x21fa93a: pop    rbx
    0x21fa93b: pop    r14
    0x21fa93d: ret
    0x21fa93e: mov    rbx,rax
    0x21fa941: mov    rdi,r14
    0x21fa944: call   1e79f60 <operator delete(void*)@plt>
    0x21fa949: mov    rdi,rbx
    0x21fa94c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fa7c0);
}

// XP2 pending 0x21fa960
const char * GossipCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fa960: lea    rax,[rip+0xc40c75]        # 2e3b5dc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x59bc>
    0x21fa967: ret
    */
    xp2::unimplemented(0x21fa960);
}

// XP2 pending 0x21fa970
const char * GossipCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fa970: lea    rax,[rip+0xc40c82]        # 2e3b5f9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x59d9>
    0x21fa977: ret
    */
    xp2::unimplemented(0x21fa970);
}

} // namespace xp2::GameCore::Definition
