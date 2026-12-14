#include "xp2/GameCore/Definition/GoodyHutCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fa140
GameCore::Definition::GoodyHut * GoodyHutCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fa140: push   r14
    0x21fa142: push   rbx
    0x21fa143: push   rax
    0x21fa144: mov    r14,rdi
    0x21fa147: mov    edi,0x58
    0x21fa14c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fa151: mov    rbx,rax
    0x21fa154: xorps  xmm0,xmm0
    0x21fa157: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21fa15b: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fa15f: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fa163: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fa167: movaps XMMWORD PTR [rbx],xmm0
    0x21fa16a: mov    QWORD PTR [rbx+0x50],0x0
    0x21fa172: mov    rdi,rbx
    0x21fa175: call   1f84230 <GameCore::Definition::GoodyHut::GoodyHut()@plt>
    0x21fa17a: mov    rax,QWORD PTR [r14]
    0x21fa17d: xor    esi,esi
    0x21fa17f: mov    rdi,r14
    0x21fa182: call   QWORD PTR [rax+0xf8]
    0x21fa188: mov    rdi,rbx
    0x21fa18b: mov    esi,eax
    0x21fa18d: call   1e92700 <GameCore::Definition::GoodyHut::SetDatabaseRowId(int)@plt>
    0x21fa192: mov    rax,QWORD PTR [r14]
    0x21fa195: mov    esi,0x1
    0x21fa19a: mov    rdi,r14
    0x21fa19d: call   QWORD PTR [rax+0xe8]
    0x21fa1a3: mov    rdi,rbx
    0x21fa1a6: mov    rsi,rax
    0x21fa1a9: call   1eda8d0 <GameCore::Definition::GoodyHut::SetGoodyHutType(char const*)@plt>
    0x21fa1ae: mov    rax,QWORD PTR [r14]
    0x21fa1b1: mov    esi,0x2
    0x21fa1b6: mov    rdi,r14
    0x21fa1b9: call   QWORD PTR [rax+0xe8]
    0x21fa1bf: mov    rdi,rbx
    0x21fa1c2: mov    rsi,rax
    0x21fa1c5: call   1e82060 <GameCore::Definition::GoodyHut::SetImprovementType(char const*)@plt>
    0x21fa1ca: mov    rax,QWORD PTR [r14]
    0x21fa1cd: mov    esi,0x3
    0x21fa1d2: mov    rdi,r14
    0x21fa1d5: call   QWORD PTR [rax+0xf0]
    0x21fa1db: movzx  esi,al
    0x21fa1de: mov    rdi,rbx
    0x21fa1e1: call   1e6ed80 <GameCore::Definition::GoodyHut::SetIsShowMoment(bool)@plt>
    0x21fa1e6: mov    rax,QWORD PTR [r14]
    0x21fa1e9: mov    esi,0x4
    0x21fa1ee: mov    rdi,r14
    0x21fa1f1: call   QWORD PTR [rax+0xf8]
    0x21fa1f7: mov    rdi,rbx
    0x21fa1fa: mov    esi,eax
    0x21fa1fc: call   1ecd390 <GameCore::Definition::GoodyHut::SetWeight(int)@plt>
    0x21fa201: mov    rax,rbx
    0x21fa204: add    rsp,0x8
    0x21fa208: pop    rbx
    0x21fa209: pop    r14
    0x21fa20b: ret
    0x21fa20c: mov    r14,rax
    0x21fa20f: mov    rdi,rbx
    0x21fa212: call   1e79f60 <operator delete(void*)@plt>
    0x21fa217: mov    rdi,r14
    0x21fa21a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fa140);
}

// XP2 pending 0x21fa220
const char * GoodyHutCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fa220: lea    rax,[rip+0xc411c6]        # 2e3b3ed <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x57cd>
    0x21fa227: ret
    */
    xp2::unimplemented(0x21fa220);
}

// XP2 pending 0x21fa230
const char * GoodyHutCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fa230: lea    rax,[rip+0xc411d5]        # 2e3b40c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x57ec>
    0x21fa237: ret
    */
    xp2::unimplemented(0x21fa230);
}

} // namespace xp2::GameCore::Definition
