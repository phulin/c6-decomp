#include "xp2/GameCore/Definition/TerrainClassCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2219f10
GameCore::Definition::TerrainClass * TerrainClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2219f10: push   r14
    0x2219f12: push   rbx
    0x2219f13: push   rax
    0x2219f14: mov    r14,rdi
    0x2219f17: mov    edi,0x48
    0x2219f1c: call   1e72570 <operator new(unsigned long)@plt>
    0x2219f21: mov    rbx,rax
    0x2219f24: xorps  xmm0,xmm0
    0x2219f27: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2219f2b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2219f2f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2219f33: movaps XMMWORD PTR [rbx],xmm0
    0x2219f36: mov    QWORD PTR [rbx+0x40],0x0
    0x2219f3e: mov    rdi,rbx
    0x2219f41: call   1ede6e0 <GameCore::Definition::TerrainClass::TerrainClass()@plt>
    0x2219f46: mov    rax,QWORD PTR [r14]
    0x2219f49: xor    esi,esi
    0x2219f4b: mov    rdi,r14
    0x2219f4e: call   QWORD PTR [rax+0xf8]
    0x2219f54: mov    rdi,rbx
    0x2219f57: mov    esi,eax
    0x2219f59: call   1fa8aa0 <GameCore::Definition::TerrainClass::SetDatabaseRowId(int)@plt>
    0x2219f5e: mov    rax,QWORD PTR [r14]
    0x2219f61: mov    esi,0x1
    0x2219f66: mov    rdi,r14
    0x2219f69: call   QWORD PTR [rax+0xe8]
    0x2219f6f: mov    rdi,rbx
    0x2219f72: mov    rsi,rax
    0x2219f75: call   1f31730 <GameCore::Definition::TerrainClass::SetName(char const*)@plt>
    0x2219f7a: mov    rax,QWORD PTR [r14]
    0x2219f7d: mov    esi,0x2
    0x2219f82: mov    rdi,r14
    0x2219f85: call   QWORD PTR [rax+0xe8]
    0x2219f8b: mov    rdi,rbx
    0x2219f8e: mov    rsi,rax
    0x2219f91: call   1e5ea40 <GameCore::Definition::TerrainClass::SetTerrainClassType(char const*)@plt>
    0x2219f96: mov    rax,rbx
    0x2219f99: add    rsp,0x8
    0x2219f9d: pop    rbx
    0x2219f9e: pop    r14
    0x2219fa0: ret
    0x2219fa1: mov    r14,rax
    0x2219fa4: mov    rdi,rbx
    0x2219fa7: call   1e79f60 <operator delete(void*)@plt>
    0x2219fac: mov    rdi,r14
    0x2219faf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2219f10);
}

// XP2 pending 0x2219fc0
const char * TerrainClassCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2219fc0: lea    rax,[rip+0xc28369]        # 2e42330 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc710>
    0x2219fc7: ret
    */
    xp2::unimplemented(0x2219fc0);
}

// XP2 pending 0x2219fd0
const char * TerrainClassCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2219fd0: lea    rax,[rip+0xc2837d]        # 2e42354 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc734>
    0x2219fd7: ret
    */
    xp2::unimplemented(0x2219fd0);
}

} // namespace xp2::GameCore::Definition
