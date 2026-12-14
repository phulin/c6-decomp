#include "xp2/GameCore/Definition/Building_GreatPersonPointCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21edd30
GameCore::Definition::Building_GreatPersonPoint * Building_GreatPersonPointCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21edd30: push   r14
    0x21edd32: push   rbx
    0x21edd33: push   rax
    0x21edd34: mov    r14,rdi
    0x21edd37: mov    edi,0x40
    0x21edd3c: call   1e72570 <operator new(unsigned long)@plt>
    0x21edd41: mov    rbx,rax
    0x21edd44: xorps  xmm0,xmm0
    0x21edd47: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21edd4b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21edd4f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21edd53: movaps XMMWORD PTR [rbx],xmm0
    0x21edd56: mov    rdi,rbx
    0x21edd59: call   1ee03b0 <GameCore::Definition::Building_GreatPersonPoint::Building_GreatPersonPoint()@plt>
    0x21edd5e: mov    rax,QWORD PTR [r14]
    0x21edd61: xor    esi,esi
    0x21edd63: mov    rdi,r14
    0x21edd66: call   QWORD PTR [rax+0xf8]
    0x21edd6c: mov    rdi,rbx
    0x21edd6f: mov    esi,eax
    0x21edd71: call   1ea2a40 <GameCore::Definition::Building_GreatPersonPoint::SetDatabaseRowId(int)@plt>
    0x21edd76: mov    rax,QWORD PTR [r14]
    0x21edd79: mov    esi,0x1
    0x21edd7e: mov    rdi,r14
    0x21edd81: call   QWORD PTR [rax+0xe8]
    0x21edd87: mov    rdi,rbx
    0x21edd8a: mov    rsi,rax
    0x21edd8d: call   1e23ed0 <GameCore::Definition::Building_GreatPersonPoint::SetBuildingType(char const*)@plt>
    0x21edd92: mov    rax,QWORD PTR [r14]
    0x21edd95: mov    esi,0x2
    0x21edd9a: mov    rdi,r14
    0x21edd9d: call   QWORD PTR [rax+0xe8]
    0x21edda3: mov    rdi,rbx
    0x21edda6: mov    rsi,rax
    0x21edda9: call   1fb3ba0 <GameCore::Definition::Building_GreatPersonPoint::SetGreatPersonClassType(char const*)@plt>
    0x21eddae: mov    rax,QWORD PTR [r14]
    0x21eddb1: mov    esi,0x3
    0x21eddb6: mov    rdi,r14
    0x21eddb9: call   QWORD PTR [rax+0xf8]
    0x21eddbf: mov    rdi,rbx
    0x21eddc2: mov    esi,eax
    0x21eddc4: call   1f4c500 <GameCore::Definition::Building_GreatPersonPoint::SetPointsPerTurn(int)@plt>
    0x21eddc9: mov    rax,rbx
    0x21eddcc: add    rsp,0x8
    0x21eddd0: pop    rbx
    0x21eddd1: pop    r14
    0x21eddd3: ret
    0x21eddd4: mov    r14,rax
    0x21eddd7: mov    rdi,rbx
    0x21eddda: call   1e79f60 <operator delete(void*)@plt>
    0x21edddf: mov    rdi,r14
    0x21edde2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21edd30);
}

// XP2 pending 0x21eddf0
const char * Building_GreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eddf0: lea    rax,[rip+0xc49886]        # 2e3767d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a5d>
    0x21eddf7: ret
    */
    xp2::unimplemented(0x21eddf0);
}

// XP2 pending 0x21ede00
const char * Building_GreatPersonPointCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ede00: lea    rax,[rip+0xc498a6]        # 2e376ad <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a8d>
    0x21ede07: ret
    */
    xp2::unimplemented(0x21ede00);
}

} // namespace xp2::GameCore::Definition
