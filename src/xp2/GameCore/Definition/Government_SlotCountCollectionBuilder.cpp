#include "xp2/GameCore/Definition/Government_SlotCountCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fb1e0
GameCore::Definition::Government_SlotCount * Government_SlotCountCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fb1e0: push   r14
    0x21fb1e2: push   rbx
    0x21fb1e3: push   rax
    0x21fb1e4: mov    r14,rdi
    0x21fb1e7: mov    edi,0x40
    0x21fb1ec: call   1e72570 <operator new(unsigned long)@plt>
    0x21fb1f1: mov    rbx,rax
    0x21fb1f4: xorps  xmm0,xmm0
    0x21fb1f7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fb1fb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fb1ff: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fb203: movaps XMMWORD PTR [rbx],xmm0
    0x21fb206: mov    rdi,rbx
    0x21fb209: call   1e18740 <GameCore::Definition::Government_SlotCount::Government_SlotCount()@plt>
    0x21fb20e: mov    rax,QWORD PTR [r14]
    0x21fb211: xor    esi,esi
    0x21fb213: mov    rdi,r14
    0x21fb216: call   QWORD PTR [rax+0xf8]
    0x21fb21c: mov    rdi,rbx
    0x21fb21f: mov    esi,eax
    0x21fb221: call   1f077e0 <GameCore::Definition::Government_SlotCount::SetDatabaseRowId(int)@plt>
    0x21fb226: mov    rax,QWORD PTR [r14]
    0x21fb229: mov    esi,0x1
    0x21fb22e: mov    rdi,r14
    0x21fb231: call   QWORD PTR [rax+0xe8]
    0x21fb237: mov    rdi,rbx
    0x21fb23a: mov    rsi,rax
    0x21fb23d: call   1e7a180 <GameCore::Definition::Government_SlotCount::SetGovernmentSlotType(char const*)@plt>
    0x21fb242: mov    rax,QWORD PTR [r14]
    0x21fb245: mov    esi,0x2
    0x21fb24a: mov    rdi,r14
    0x21fb24d: call   QWORD PTR [rax+0xe8]
    0x21fb253: mov    rdi,rbx
    0x21fb256: mov    rsi,rax
    0x21fb259: call   1f98ad0 <GameCore::Definition::Government_SlotCount::SetGovernmentType(char const*)@plt>
    0x21fb25e: mov    rax,QWORD PTR [r14]
    0x21fb261: mov    esi,0x3
    0x21fb266: mov    rdi,r14
    0x21fb269: call   QWORD PTR [rax+0xf8]
    0x21fb26f: mov    rdi,rbx
    0x21fb272: mov    esi,eax
    0x21fb274: call   1f899c0 <GameCore::Definition::Government_SlotCount::SetNumSlots(int)@plt>
    0x21fb279: mov    rax,rbx
    0x21fb27c: add    rsp,0x8
    0x21fb280: pop    rbx
    0x21fb281: pop    r14
    0x21fb283: ret
    0x21fb284: mov    r14,rax
    0x21fb287: mov    rdi,rbx
    0x21fb28a: call   1e79f60 <operator delete(void*)@plt>
    0x21fb28f: mov    rdi,r14
    0x21fb292: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fb1e0);
}

// XP2 pending 0x21fb2a0
const char * Government_SlotCountCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fb2a0: lea    rax,[rip+0xc40683]        # 2e3b92a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5d0a>
    0x21fb2a7: ret
    */
    xp2::unimplemented(0x21fb2a0);
}

// XP2 pending 0x21fb2b0
const char * Government_SlotCountCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fb2b0: lea    rax,[rip+0xc4069e]        # 2e3b955 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5d35>
    0x21fb2b7: ret
    */
    xp2::unimplemented(0x21fb2b0);
}

} // namespace xp2::GameCore::Definition
