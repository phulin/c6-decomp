#include "xp2/GameCore/Definition/GreatWorkSlotTypeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fdc80
GameCore::Definition::GreatWorkSlotType * GreatWorkSlotTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fdc80: push   r14
    0x21fdc82: push   rbx
    0x21fdc83: push   rax
    0x21fdc84: mov    r14,rdi
    0x21fdc87: mov    edi,0x28
    0x21fdc8c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fdc91: mov    rbx,rax
    0x21fdc94: xorps  xmm0,xmm0
    0x21fdc97: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fdc9b: movaps XMMWORD PTR [rbx],xmm0
    0x21fdc9e: mov    QWORD PTR [rbx+0x20],0x0
    0x21fdca6: mov    rdi,rbx
    0x21fdca9: call   1f360b0 <GameCore::Definition::GreatWorkSlotType::GreatWorkSlotType()@plt>
    0x21fdcae: mov    rax,QWORD PTR [r14]
    0x21fdcb1: xor    esi,esi
    0x21fdcb3: mov    rdi,r14
    0x21fdcb6: call   QWORD PTR [rax+0xf8]
    0x21fdcbc: mov    rdi,rbx
    0x21fdcbf: mov    esi,eax
    0x21fdcc1: call   1e0a740 <GameCore::Definition::GreatWorkSlotType::SetDatabaseRowId(int)@plt>
    0x21fdcc6: mov    rax,QWORD PTR [r14]
    0x21fdcc9: mov    esi,0x1
    0x21fdcce: mov    rdi,r14
    0x21fdcd1: call   QWORD PTR [rax+0xe8]
    0x21fdcd7: mov    rdi,rbx
    0x21fdcda: mov    rsi,rax
    0x21fdcdd: call   1f611a0 <GameCore::Definition::GreatWorkSlotType::SetGreatWorkSlotType(char const*)@plt>
    0x21fdce2: mov    rax,rbx
    0x21fdce5: add    rsp,0x8
    0x21fdce9: pop    rbx
    0x21fdcea: pop    r14
    0x21fdcec: ret
    0x21fdced: mov    r14,rax
    0x21fdcf0: mov    rdi,rbx
    0x21fdcf3: call   1e79f60 <operator delete(void*)@plt>
    0x21fdcf8: mov    rdi,r14
    0x21fdcfb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fdc80);
}

// XP2 pending 0x21fdd00
const char * GreatWorkSlotTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fdd00: lea    rax,[rip+0xc3ea82]        # 2e3c789 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6b69>
    0x21fdd07: ret
    */
    xp2::unimplemented(0x21fdd00);
}

// XP2 pending 0x21fdd10
const char * GreatWorkSlotTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fdd10: lea    rax,[rip+0xc3ea9a]        # 2e3c7b1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6b91>
    0x21fdd17: ret
    */
    xp2::unimplemented(0x21fdd10);
}

} // namespace xp2::GameCore::Definition
