#include "xp2/GameCore/Definition/GoodyHutSubType_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fa5a0
GameCore::Definition::GoodyHutSubType_XP2 * GoodyHutSubType_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fa5a0: push   r14
    0x21fa5a2: push   rbx
    0x21fa5a3: push   rax
    0x21fa5a4: mov    r14,rdi
    0x21fa5a7: mov    edi,0x30
    0x21fa5ac: call   1e72570 <operator new(unsigned long)@plt>
    0x21fa5b1: mov    rbx,rax
    0x21fa5b4: xorps  xmm0,xmm0
    0x21fa5b7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fa5bb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fa5bf: movaps XMMWORD PTR [rbx],xmm0
    0x21fa5c2: mov    rdi,rbx
    0x21fa5c5: call   1e0f9a0 <GameCore::Definition::GoodyHutSubType_XP2::GoodyHutSubType_XP2()@plt>
    0x21fa5ca: mov    rax,QWORD PTR [r14]
    0x21fa5cd: xor    esi,esi
    0x21fa5cf: mov    rdi,r14
    0x21fa5d2: call   QWORD PTR [rax+0xf8]
    0x21fa5d8: mov    rdi,rbx
    0x21fa5db: mov    esi,eax
    0x21fa5dd: call   1f18880 <GameCore::Definition::GoodyHutSubType_XP2::SetDatabaseRowId(int)@plt>
    0x21fa5e2: mov    rax,QWORD PTR [r14]
    0x21fa5e5: mov    esi,0x1
    0x21fa5ea: mov    rdi,r14
    0x21fa5ed: call   QWORD PTR [rax+0xf0]
    0x21fa5f3: movzx  esi,al
    0x21fa5f6: mov    rdi,rbx
    0x21fa5f9: call   1e3eec0 <GameCore::Definition::GoodyHutSubType_XP2::SetIsCityState(bool)@plt>
    0x21fa5fe: mov    rax,QWORD PTR [r14]
    0x21fa601: mov    esi,0x2
    0x21fa606: mov    rdi,r14
    0x21fa609: call   QWORD PTR [rax+0xf0]
    0x21fa60f: movzx  esi,al
    0x21fa612: mov    rdi,rbx
    0x21fa615: call   1ed3080 <GameCore::Definition::GoodyHutSubType_XP2::SetIsStrategicResources(bool)@plt>
    0x21fa61a: mov    rax,QWORD PTR [r14]
    0x21fa61d: mov    esi,0x3
    0x21fa622: mov    rdi,r14
    0x21fa625: call   QWORD PTR [rax+0xe8]
    0x21fa62b: mov    rdi,rbx
    0x21fa62e: mov    rsi,rax
    0x21fa631: call   1f4eee0 <GameCore::Definition::GoodyHutSubType_XP2::SetSubTypeGoodyHut(char const*)@plt>
    0x21fa636: mov    rax,rbx
    0x21fa639: add    rsp,0x8
    0x21fa63d: pop    rbx
    0x21fa63e: pop    r14
    0x21fa640: ret
    0x21fa641: mov    r14,rax
    0x21fa644: mov    rdi,rbx
    0x21fa647: call   1e79f60 <operator delete(void*)@plt>
    0x21fa64c: mov    rdi,r14
    0x21fa64f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fa5a0);
}

// XP2 pending 0x21fa660
const char * GoodyHutSubType_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fa660: lea    rax,[rip+0xc40ee5]        # 2e3b54c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x592c>
    0x21fa667: ret
    */
    xp2::unimplemented(0x21fa660);
}

// XP2 pending 0x21fa670
const char * GoodyHutSubType_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fa670: lea    rax,[rip+0xc40eff]        # 2e3b576 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5956>
    0x21fa677: ret
    */
    xp2::unimplemented(0x21fa670);
}

} // namespace xp2::GameCore::Definition
