#include "xp2/GameCore/Definition/District_CitizenGreatPersonPointCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f56d0
GameCore::Definition::District_CitizenGreatPersonPoint * District_CitizenGreatPersonPointCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f56d0: push   r14
    0x21f56d2: push   rbx
    0x21f56d3: push   rax
    0x21f56d4: mov    r14,rdi
    0x21f56d7: mov    edi,0x40
    0x21f56dc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f56e1: mov    rbx,rax
    0x21f56e4: xorps  xmm0,xmm0
    0x21f56e7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f56eb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f56ef: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f56f3: movaps XMMWORD PTR [rbx],xmm0
    0x21f56f6: mov    rdi,rbx
    0x21f56f9: call   1e95c80 <GameCore::Definition::District_CitizenGreatPersonPoint::District_CitizenGreatPersonPoint()@plt>
    0x21f56fe: mov    rax,QWORD PTR [r14]
    0x21f5701: xor    esi,esi
    0x21f5703: mov    rdi,r14
    0x21f5706: call   QWORD PTR [rax+0xf8]
    0x21f570c: mov    rdi,rbx
    0x21f570f: mov    esi,eax
    0x21f5711: call   1e447d0 <GameCore::Definition::District_CitizenGreatPersonPoint::SetDatabaseRowId(int)@plt>
    0x21f5716: mov    rax,QWORD PTR [r14]
    0x21f5719: mov    esi,0x1
    0x21f571e: mov    rdi,r14
    0x21f5721: call   QWORD PTR [rax+0xe8]
    0x21f5727: mov    rdi,rbx
    0x21f572a: mov    rsi,rax
    0x21f572d: call   1f76700 <GameCore::Definition::District_CitizenGreatPersonPoint::SetDistrictType(char const*)@plt>
    0x21f5732: mov    rax,QWORD PTR [r14]
    0x21f5735: mov    esi,0x2
    0x21f573a: mov    rdi,r14
    0x21f573d: call   QWORD PTR [rax+0xe8]
    0x21f5743: mov    rdi,rbx
    0x21f5746: mov    rsi,rax
    0x21f5749: call   1ee37f0 <GameCore::Definition::District_CitizenGreatPersonPoint::SetGreatPersonClassType(char const*)@plt>
    0x21f574e: mov    rax,QWORD PTR [r14]
    0x21f5751: mov    esi,0x3
    0x21f5756: mov    rdi,r14
    0x21f5759: call   QWORD PTR [rax+0xf8]
    0x21f575f: mov    rdi,rbx
    0x21f5762: mov    esi,eax
    0x21f5764: call   1ec7a50 <GameCore::Definition::District_CitizenGreatPersonPoint::SetPointsPerTurn(int)@plt>
    0x21f5769: mov    rax,rbx
    0x21f576c: add    rsp,0x8
    0x21f5770: pop    rbx
    0x21f5771: pop    r14
    0x21f5773: ret
    0x21f5774: mov    r14,rax
    0x21f5777: mov    rdi,rbx
    0x21f577a: call   1e79f60 <operator delete(void*)@plt>
    0x21f577f: mov    rdi,r14
    0x21f5782: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f56d0);
}

// XP2 pending 0x21f5790
const char * District_CitizenGreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f5790: lea    rax,[rip+0xc4455c]        # 2e39cf3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x40d3>
    0x21f5797: ret
    */
    xp2::unimplemented(0x21f5790);
}

// XP2 pending 0x21f57a0
const char * District_CitizenGreatPersonPointCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f57a0: lea    rax,[rip+0xc44583]        # 2e39d2a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x410a>
    0x21f57a7: ret
    */
    xp2::unimplemented(0x21f57a0);
}

} // namespace xp2::GameCore::Definition
