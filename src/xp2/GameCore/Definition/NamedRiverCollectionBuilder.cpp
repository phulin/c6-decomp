#include "xp2/GameCore/Definition/NamedRiverCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22040e0
GameCore::Definition::NamedRiver * NamedRiverCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22040e0: push   r14
    0x22040e2: push   rbx
    0x22040e3: push   rax
    0x22040e4: mov    r14,rdi
    0x22040e7: mov    edi,0x48
    0x22040ec: call   1e72570 <operator new(unsigned long)@plt>
    0x22040f1: mov    rbx,rax
    0x22040f4: xorps  xmm0,xmm0
    0x22040f7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x22040fb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22040ff: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2204103: movaps XMMWORD PTR [rbx],xmm0
    0x2204106: mov    QWORD PTR [rbx+0x40],0x0
    0x220410e: mov    rdi,rbx
    0x2204111: call   1e11400 <GameCore::Definition::NamedRiver::NamedRiver()@plt>
    0x2204116: mov    rax,QWORD PTR [r14]
    0x2204119: xor    esi,esi
    0x220411b: mov    rdi,r14
    0x220411e: call   QWORD PTR [rax+0xf8]
    0x2204124: mov    rdi,rbx
    0x2204127: mov    esi,eax
    0x2204129: call   1f793d0 <GameCore::Definition::NamedRiver::SetDatabaseRowId(int)@plt>
    0x220412e: mov    rax,QWORD PTR [r14]
    0x2204131: mov    esi,0x1
    0x2204136: mov    rdi,r14
    0x2204139: call   QWORD PTR [rax+0xe8]
    0x220413f: mov    rdi,rbx
    0x2204142: mov    rsi,rax
    0x2204145: call   1e7d1f0 <GameCore::Definition::NamedRiver::SetName(char const*)@plt>
    0x220414a: mov    rax,QWORD PTR [r14]
    0x220414d: mov    esi,0x2
    0x2204152: mov    rdi,r14
    0x2204155: call   QWORD PTR [rax+0xe8]
    0x220415b: mov    rdi,rbx
    0x220415e: mov    rsi,rax
    0x2204161: call   1e21520 <GameCore::Definition::NamedRiver::SetNamedRiverType(char const*)@plt>
    0x2204166: mov    rax,rbx
    0x2204169: add    rsp,0x8
    0x220416d: pop    rbx
    0x220416e: pop    r14
    0x2204170: ret
    0x2204171: mov    r14,rax
    0x2204174: mov    rdi,rbx
    0x2204177: call   1e79f60 <operator delete(void*)@plt>
    0x220417c: mov    rdi,r14
    0x220417f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22040e0);
}

// XP2 pending 0x2204190
const char * NamedRiverCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2204190: lea    rax,[rip+0xc3a6fd]        # 2e3e894 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8c74>
    0x2204197: ret
    */
    xp2::unimplemented(0x2204190);
}

// XP2 pending 0x22041a0
const char * NamedRiverCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22041a0: lea    rax,[rip+0xc3a70e]        # 2e3e8b5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8c95>
    0x22041a7: ret
    */
    xp2::unimplemented(0x22041a0);
}

} // namespace xp2::GameCore::Definition
