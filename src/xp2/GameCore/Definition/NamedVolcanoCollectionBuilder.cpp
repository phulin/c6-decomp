#include "xp2/GameCore/Definition/NamedVolcanoCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2204580
GameCore::Definition::NamedVolcano * NamedVolcanoCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2204580: push   r14
    0x2204582: push   rbx
    0x2204583: push   rax
    0x2204584: mov    r14,rdi
    0x2204587: mov    edi,0x48
    0x220458c: call   1e72570 <operator new(unsigned long)@plt>
    0x2204591: mov    rbx,rax
    0x2204594: xorps  xmm0,xmm0
    0x2204597: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x220459b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220459f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22045a3: movaps XMMWORD PTR [rbx],xmm0
    0x22045a6: mov    QWORD PTR [rbx+0x40],0x0
    0x22045ae: mov    rdi,rbx
    0x22045b1: call   1f58e40 <GameCore::Definition::NamedVolcano::NamedVolcano()@plt>
    0x22045b6: mov    rax,QWORD PTR [r14]
    0x22045b9: xor    esi,esi
    0x22045bb: mov    rdi,r14
    0x22045be: call   QWORD PTR [rax+0xf8]
    0x22045c4: mov    rdi,rbx
    0x22045c7: mov    esi,eax
    0x22045c9: call   1fb6300 <GameCore::Definition::NamedVolcano::SetDatabaseRowId(int)@plt>
    0x22045ce: mov    rax,QWORD PTR [r14]
    0x22045d1: mov    esi,0x1
    0x22045d6: mov    rdi,r14
    0x22045d9: call   QWORD PTR [rax+0xe8]
    0x22045df: mov    rdi,rbx
    0x22045e2: mov    rsi,rax
    0x22045e5: call   1f274a0 <GameCore::Definition::NamedVolcano::SetName(char const*)@plt>
    0x22045ea: mov    rax,QWORD PTR [r14]
    0x22045ed: mov    esi,0x2
    0x22045f2: mov    rdi,r14
    0x22045f5: call   QWORD PTR [rax+0xe8]
    0x22045fb: mov    rdi,rbx
    0x22045fe: mov    rsi,rax
    0x2204601: call   1edaec0 <GameCore::Definition::NamedVolcano::SetNamedVolcanoType(char const*)@plt>
    0x2204606: mov    rax,rbx
    0x2204609: add    rsp,0x8
    0x220460d: pop    rbx
    0x220460e: pop    r14
    0x2204610: ret
    0x2204611: mov    r14,rax
    0x2204614: mov    rdi,rbx
    0x2204617: call   1e79f60 <operator delete(void*)@plt>
    0x220461c: mov    rdi,r14
    0x220461f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2204580);
}

// XP2 pending 0x2204630
const char * NamedVolcanoCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2204630: lea    rax,[rip+0xc3a429]        # 2e3ea60 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8e40>
    0x2204637: ret
    */
    xp2::unimplemented(0x2204630);
}

// XP2 pending 0x2204640
const char * NamedVolcanoCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2204640: lea    rax,[rip+0xc3a43d]        # 2e3ea84 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8e64>
    0x2204647: ret
    */
    xp2::unimplemented(0x2204640);
}

} // namespace xp2::GameCore::Definition
