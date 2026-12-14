#include "xp2/GameCore/Definition/CoastalLowlandCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f0370
GameCore::Definition::CoastalLowland * CoastalLowlandCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f0370: push   r14
    0x21f0372: push   rbx
    0x21f0373: push   rax
    0x21f0374: mov    r14,rdi
    0x21f0377: mov    edi,0x50
    0x21f037c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f0381: mov    rbx,rax
    0x21f0384: xorps  xmm0,xmm0
    0x21f0387: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21f038b: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f038f: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f0393: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f0397: movaps XMMWORD PTR [rbx],xmm0
    0x21f039a: mov    rdi,rbx
    0x21f039d: call   1ea9ec0 <GameCore::Definition::CoastalLowland::CoastalLowland()@plt>
    0x21f03a2: mov    rax,QWORD PTR [r14]
    0x21f03a5: xor    esi,esi
    0x21f03a7: mov    rdi,r14
    0x21f03aa: call   QWORD PTR [rax+0xf8]
    0x21f03b0: mov    rdi,rbx
    0x21f03b3: mov    esi,eax
    0x21f03b5: call   1e7d150 <GameCore::Definition::CoastalLowland::SetDatabaseRowId(int)@plt>
    0x21f03ba: mov    rax,QWORD PTR [r14]
    0x21f03bd: mov    esi,0x1
    0x21f03c2: mov    rdi,r14
    0x21f03c5: call   QWORD PTR [rax+0xe8]
    0x21f03cb: mov    rdi,rbx
    0x21f03ce: mov    rsi,rax
    0x21f03d1: call   1e34180 <GameCore::Definition::CoastalLowland::SetCoastalLowlandType(char const*)@plt>
    0x21f03d6: mov    rax,QWORD PTR [r14]
    0x21f03d9: mov    esi,0x2
    0x21f03de: mov    rdi,r14
    0x21f03e1: call   QWORD PTR [rax+0xe8]
    0x21f03e7: mov    rdi,rbx
    0x21f03ea: mov    rsi,rax
    0x21f03ed: call   1e0d1d0 <GameCore::Definition::CoastalLowland::SetDescription(char const*)@plt>
    0x21f03f2: mov    rax,QWORD PTR [r14]
    0x21f03f5: mov    esi,0x3
    0x21f03fa: mov    rdi,r14
    0x21f03fd: call   QWORD PTR [rax+0xe8]
    0x21f0403: mov    rdi,rbx
    0x21f0406: mov    rsi,rax
    0x21f0409: call   1f88410 <GameCore::Definition::CoastalLowland::SetFloodedEvent(char const*)@plt>
    0x21f040e: mov    rax,QWORD PTR [r14]
    0x21f0411: mov    esi,0x4
    0x21f0416: mov    rdi,r14
    0x21f0419: call   QWORD PTR [rax+0xe8]
    0x21f041f: mov    rdi,rbx
    0x21f0422: mov    rsi,rax
    0x21f0425: call   1eb5070 <GameCore::Definition::CoastalLowland::SetName(char const*)@plt>
    0x21f042a: mov    rax,QWORD PTR [r14]
    0x21f042d: mov    esi,0x5
    0x21f0432: mov    rdi,r14
    0x21f0435: call   QWORD PTR [rax+0xe8]
    0x21f043b: mov    rdi,rbx
    0x21f043e: mov    rsi,rax
    0x21f0441: call   1ee6220 <GameCore::Definition::CoastalLowland::SetSubmergedEvent(char const*)@plt>
    0x21f0446: mov    rax,rbx
    0x21f0449: add    rsp,0x8
    0x21f044d: pop    rbx
    0x21f044e: pop    r14
    0x21f0450: ret
    0x21f0451: mov    r14,rax
    0x21f0454: mov    rdi,rbx
    0x21f0457: call   1e79f60 <operator delete(void*)@plt>
    0x21f045c: mov    rdi,r14
    0x21f045f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f0370);
}

// XP2 pending 0x21f0470
const char * CoastalLowlandCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f0470: lea    rax,[rip+0xc47fd5]        # 2e3844c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x282c>
    0x21f0477: ret
    */
    xp2::unimplemented(0x21f0470);
}

// XP2 pending 0x21f0480
const char * CoastalLowlandCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f0480: lea    rax,[rip+0xc47fea]        # 2e38471 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2851>
    0x21f0487: ret
    */
    xp2::unimplemented(0x21f0480);
}

} // namespace xp2::GameCore::Definition
