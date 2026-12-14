#include "xp2/GameCore/Definition/UnitOperation_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221d860
GameCore::Definition::UnitOperation_XP2 * UnitOperation_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221d860: push   r14
    0x221d862: push   rbx
    0x221d863: push   rax
    0x221d864: mov    r14,rdi
    0x221d867: mov    edi,0x30
    0x221d86c: call   1e72570 <operator new(unsigned long)@plt>
    0x221d871: mov    rbx,rax
    0x221d874: xorps  xmm0,xmm0
    0x221d877: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221d87b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221d87f: movaps XMMWORD PTR [rbx],xmm0
    0x221d882: mov    rdi,rbx
    0x221d885: call   1e8de70 <GameCore::Definition::UnitOperation_XP2::UnitOperation_XP2()@plt>
    0x221d88a: mov    rax,QWORD PTR [r14]
    0x221d88d: xor    esi,esi
    0x221d88f: mov    rdi,r14
    0x221d892: call   QWORD PTR [rax+0xf8]
    0x221d898: mov    rdi,rbx
    0x221d89b: mov    esi,eax
    0x221d89d: call   1ef5150 <GameCore::Definition::UnitOperation_XP2::SetDatabaseRowId(int)@plt>
    0x221d8a2: mov    rax,QWORD PTR [r14]
    0x221d8a5: mov    esi,0x1
    0x221d8aa: mov    rdi,r14
    0x221d8ad: call   QWORD PTR [rax+0xf8]
    0x221d8b3: mov    rdi,rbx
    0x221d8b6: mov    esi,eax
    0x221d8b8: call   1f326d0 <GameCore::Definition::UnitOperation_XP2::SetCO2Production(int)@plt>
    0x221d8bd: mov    rax,QWORD PTR [r14]
    0x221d8c0: mov    esi,0x2
    0x221d8c5: mov    rdi,r14
    0x221d8c8: call   QWORD PTR [rax+0xf0]
    0x221d8ce: movzx  esi,al
    0x221d8d1: mov    rdi,rbx
    0x221d8d4: call   1f3b830 <GameCore::Definition::UnitOperation_XP2::SetIsIsDisabled(bool)@plt>
    0x221d8d9: mov    rax,QWORD PTR [r14]
    0x221d8dc: mov    esi,0x3
    0x221d8e1: mov    rdi,r14
    0x221d8e4: call   QWORD PTR [rax+0xe8]
    0x221d8ea: mov    rdi,rbx
    0x221d8ed: mov    rsi,rax
    0x221d8f0: call   1f19640 <GameCore::Definition::UnitOperation_XP2::SetOperationType(char const*)@plt>
    0x221d8f5: mov    rax,rbx
    0x221d8f8: add    rsp,0x8
    0x221d8fc: pop    rbx
    0x221d8fd: pop    r14
    0x221d8ff: ret
    0x221d900: mov    r14,rax
    0x221d903: mov    rdi,rbx
    0x221d906: call   1e79f60 <operator delete(void*)@plt>
    0x221d90b: mov    rdi,r14
    0x221d90e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221d860);
}

// XP2 pending 0x221d920
const char * UnitOperation_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221d920: lea    rax,[rip+0xc25785]        # 2e430ac <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd48c>
    0x221d927: ret
    */
    xp2::unimplemented(0x221d920);
}

// XP2 pending 0x221d930
const char * UnitOperation_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221d930: lea    rax,[rip+0xc2579d]        # 2e430d4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd4b4>
    0x221d937: ret
    */
    xp2::unimplemented(0x221d930);
}

} // namespace xp2::GameCore::Definition
