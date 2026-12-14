#include "xp2/GameCore/Definition/Government_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fb320
GameCore::Definition::Government_XP2 * Government_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fb320: push   r14
    0x21fb322: push   rbx
    0x21fb323: push   rax
    0x21fb324: mov    r14,rdi
    0x21fb327: mov    edi,0x28
    0x21fb32c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fb331: mov    rbx,rax
    0x21fb334: xorps  xmm0,xmm0
    0x21fb337: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fb33b: movaps XMMWORD PTR [rbx],xmm0
    0x21fb33e: mov    QWORD PTR [rbx+0x20],0x0
    0x21fb346: mov    rdi,rbx
    0x21fb349: call   1ef30e0 <GameCore::Definition::Government_XP2::Government_XP2()@plt>
    0x21fb34e: mov    rax,QWORD PTR [r14]
    0x21fb351: xor    esi,esi
    0x21fb353: mov    rdi,r14
    0x21fb356: call   QWORD PTR [rax+0xf8]
    0x21fb35c: mov    rdi,rbx
    0x21fb35f: mov    esi,eax
    0x21fb361: call   1f06b40 <GameCore::Definition::Government_XP2::SetDatabaseRowId(int)@plt>
    0x21fb366: mov    rax,QWORD PTR [r14]
    0x21fb369: mov    esi,0x1
    0x21fb36e: mov    rdi,r14
    0x21fb371: call   QWORD PTR [rax+0xf8]
    0x21fb377: mov    rdi,rbx
    0x21fb37a: mov    esi,eax
    0x21fb37c: call   1e5a510 <GameCore::Definition::Government_XP2::SetFavor(int)@plt>
    0x21fb381: mov    rax,QWORD PTR [r14]
    0x21fb384: mov    esi,0x2
    0x21fb389: mov    rdi,r14
    0x21fb38c: call   QWORD PTR [rax+0xe8]
    0x21fb392: mov    rdi,rbx
    0x21fb395: mov    rsi,rax
    0x21fb398: call   1ecca10 <GameCore::Definition::Government_XP2::SetGovernmentType(char const*)@plt>
    0x21fb39d: mov    rax,rbx
    0x21fb3a0: add    rsp,0x8
    0x21fb3a4: pop    rbx
    0x21fb3a5: pop    r14
    0x21fb3a7: ret
    0x21fb3a8: mov    r14,rax
    0x21fb3ab: mov    rdi,rbx
    0x21fb3ae: call   1e79f60 <operator delete(void*)@plt>
    0x21fb3b3: mov    rdi,r14
    0x21fb3b6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fb320);
}

// XP2 pending 0x21fb3c0
const char * Government_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fb3c0: lea    rax,[rip+0xc405f3]        # 2e3b9ba <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5d9a>
    0x21fb3c7: ret
    */
    xp2::unimplemented(0x21fb3c0);
}

// XP2 pending 0x21fb3d0
const char * Government_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fb3d0: lea    rax,[rip+0xc40608]        # 2e3b9df <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5dbf>
    0x21fb3d7: ret
    */
    xp2::unimplemented(0x21fb3d0);
}

} // namespace xp2::GameCore::Definition
