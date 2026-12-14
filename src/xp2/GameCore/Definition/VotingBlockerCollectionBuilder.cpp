#include "xp2/GameCore/Definition/VotingBlockerCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221f270
GameCore::Definition::VotingBlocker * VotingBlockerCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221f270: push   r14
    0x221f272: push   rbx
    0x221f273: push   rax
    0x221f274: mov    r14,rdi
    0x221f277: mov    edi,0x38
    0x221f27c: call   1e72570 <operator new(unsigned long)@plt>
    0x221f281: mov    rbx,rax
    0x221f284: xorps  xmm0,xmm0
    0x221f287: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221f28b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221f28f: movaps XMMWORD PTR [rbx],xmm0
    0x221f292: mov    QWORD PTR [rbx+0x30],0x0
    0x221f29a: mov    rdi,rbx
    0x221f29d: call   1e41410 <GameCore::Definition::VotingBlocker::VotingBlocker()@plt>
    0x221f2a2: mov    rax,QWORD PTR [r14]
    0x221f2a5: xor    esi,esi
    0x221f2a7: mov    rdi,r14
    0x221f2aa: call   QWORD PTR [rax+0xf8]
    0x221f2b0: mov    rdi,rbx
    0x221f2b3: mov    esi,eax
    0x221f2b5: call   1f89f10 <GameCore::Definition::VotingBlocker::SetDatabaseRowId(int)@plt>
    0x221f2ba: mov    rax,QWORD PTR [r14]
    0x221f2bd: mov    esi,0x1
    0x221f2c2: mov    rdi,r14
    0x221f2c5: call   QWORD PTR [rax+0xe8]
    0x221f2cb: mov    rdi,rbx
    0x221f2ce: mov    rsi,rax
    0x221f2d1: call   1e0da20 <GameCore::Definition::VotingBlocker::SetDescription(char const*)@plt>
    0x221f2d6: mov    rax,QWORD PTR [r14]
    0x221f2d9: mov    esi,0x2
    0x221f2de: mov    rdi,r14
    0x221f2e1: call   QWORD PTR [rax+0xf0]
    0x221f2e7: movzx  esi,al
    0x221f2ea: mov    rdi,rbx
    0x221f2ed: call   1fa6390 <GameCore::Definition::VotingBlocker::SetIsNoDownvote(bool)@plt>
    0x221f2f2: mov    rax,QWORD PTR [r14]
    0x221f2f5: mov    esi,0x3
    0x221f2fa: mov    rdi,r14
    0x221f2fd: call   QWORD PTR [rax+0xf0]
    0x221f303: movzx  esi,al
    0x221f306: mov    rdi,rbx
    0x221f309: call   1ea1170 <GameCore::Definition::VotingBlocker::SetIsNoUpvote(bool)@plt>
    0x221f30e: mov    rax,QWORD PTR [r14]
    0x221f311: mov    esi,0x4
    0x221f316: mov    rdi,r14
    0x221f319: call   QWORD PTR [rax+0xe8]
    0x221f31f: mov    rdi,rbx
    0x221f322: mov    rsi,rax
    0x221f325: call   1e837e0 <GameCore::Definition::VotingBlocker::SetVotingBlockerType(char const*)@plt>
    0x221f32a: mov    rax,rbx
    0x221f32d: add    rsp,0x8
    0x221f331: pop    rbx
    0x221f332: pop    r14
    0x221f334: ret
    0x221f335: mov    r14,rax
    0x221f338: mov    rdi,rbx
    0x221f33b: call   1e79f60 <operator delete(void*)@plt>
    0x221f340: mov    rdi,r14
    0x221f343: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221f270);
}

// XP2 pending 0x221f350
const char * VotingBlockerCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221f350: lea    rax,[rip+0xc24636]        # 2e4398d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdd6d>
    0x221f357: ret
    */
    xp2::unimplemented(0x221f350);
}

// XP2 pending 0x221f360
const char * VotingBlockerCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221f360: lea    rax,[rip+0xc2464a]        # 2e439b1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdd91>
    0x221f367: ret
    */
    xp2::unimplemented(0x221f360);
}

} // namespace xp2::GameCore::Definition
