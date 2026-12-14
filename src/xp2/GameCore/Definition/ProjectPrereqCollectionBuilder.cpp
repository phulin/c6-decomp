#include "xp2/GameCore/Definition/ProjectPrereqCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2206740
GameCore::Definition::ProjectPrereq * ProjectPrereqCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2206740: push   r14
    0x2206742: push   rbx
    0x2206743: push   rax
    0x2206744: mov    r14,rdi
    0x2206747: mov    edi,0x40
    0x220674c: call   1e72570 <operator new(unsigned long)@plt>
    0x2206751: mov    rbx,rax
    0x2206754: xorps  xmm0,xmm0
    0x2206757: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x220675b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220675f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2206763: movaps XMMWORD PTR [rbx],xmm0
    0x2206766: mov    rdi,rbx
    0x2206769: call   1fa8190 <GameCore::Definition::ProjectPrereq::ProjectPrereq()@plt>
    0x220676e: mov    rax,QWORD PTR [r14]
    0x2206771: xor    esi,esi
    0x2206773: mov    rdi,r14
    0x2206776: call   QWORD PTR [rax+0xf8]
    0x220677c: mov    rdi,rbx
    0x220677f: mov    esi,eax
    0x2206781: call   1f61b60 <GameCore::Definition::ProjectPrereq::SetDatabaseRowId(int)@plt>
    0x2206786: mov    rax,QWORD PTR [r14]
    0x2206789: mov    esi,0x1
    0x220678e: mov    rdi,r14
    0x2206791: call   QWORD PTR [rax+0xf8]
    0x2206797: mov    rdi,rbx
    0x220679a: mov    esi,eax
    0x220679c: call   1e09d50 <GameCore::Definition::ProjectPrereq::SetMinimumPlayerInstances(int)@plt>
    0x22067a1: mov    rax,QWORD PTR [r14]
    0x22067a4: mov    esi,0x2
    0x22067a9: mov    rdi,r14
    0x22067ac: call   QWORD PTR [rax+0xe8]
    0x22067b2: mov    rdi,rbx
    0x22067b5: mov    rsi,rax
    0x22067b8: call   1eec7d0 <GameCore::Definition::ProjectPrereq::SetPrereqProjectType(char const*)@plt>
    0x22067bd: mov    rax,QWORD PTR [r14]
    0x22067c0: mov    esi,0x3
    0x22067c5: mov    rdi,r14
    0x22067c8: call   QWORD PTR [rax+0xe8]
    0x22067ce: mov    rdi,rbx
    0x22067d1: mov    rsi,rax
    0x22067d4: call   1e69190 <GameCore::Definition::ProjectPrereq::SetProjectType(char const*)@plt>
    0x22067d9: mov    rax,rbx
    0x22067dc: add    rsp,0x8
    0x22067e0: pop    rbx
    0x22067e1: pop    r14
    0x22067e3: ret
    0x22067e4: mov    r14,rax
    0x22067e7: mov    rdi,rbx
    0x22067ea: call   1e79f60 <operator delete(void*)@plt>
    0x22067ef: mov    rdi,r14
    0x22067f2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2206740);
}

// XP2 pending 0x2206800
const char * ProjectPrereqCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2206800: lea    rax,[rip+0xc38a84]        # 2e3f28b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x966b>
    0x2206807: ret
    */
    xp2::unimplemented(0x2206800);
}

// XP2 pending 0x2206810
const char * ProjectPrereqCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2206810: lea    rax,[rip+0xc38a98]        # 2e3f2af <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x968f>
    0x2206817: ret
    */
    xp2::unimplemented(0x2206810);
}

} // namespace xp2::GameCore::Definition
