#include "xp2/GameCore/Definition/GovernmentSlotCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21faf90
GameCore::Definition::GovernmentSlot * GovernmentSlotCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21faf90: push   r14
    0x21faf92: push   rbx
    0x21faf93: push   rax
    0x21faf94: mov    r14,rdi
    0x21faf97: mov    edi,0x38
    0x21faf9c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fafa1: mov    rbx,rax
    0x21fafa4: xorps  xmm0,xmm0
    0x21fafa7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fafab: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fafaf: movaps XMMWORD PTR [rbx],xmm0
    0x21fafb2: mov    QWORD PTR [rbx+0x30],0x0
    0x21fafba: mov    rdi,rbx
    0x21fafbd: call   1eb0ee0 <GameCore::Definition::GovernmentSlot::GovernmentSlot()@plt>
    0x21fafc2: mov    rax,QWORD PTR [r14]
    0x21fafc5: xor    esi,esi
    0x21fafc7: mov    rdi,r14
    0x21fafca: call   QWORD PTR [rax+0xf8]
    0x21fafd0: mov    rdi,rbx
    0x21fafd3: mov    esi,eax
    0x21fafd5: call   1ee85e0 <GameCore::Definition::GovernmentSlot::SetDatabaseRowId(int)@plt>
    0x21fafda: mov    rax,QWORD PTR [r14]
    0x21fafdd: mov    esi,0x1
    0x21fafe2: mov    rdi,r14
    0x21fafe5: call   QWORD PTR [rax+0xf0]
    0x21fafeb: movzx  esi,al
    0x21fafee: mov    rdi,rbx
    0x21faff1: call   1f494f0 <GameCore::Definition::GovernmentSlot::SetIsAllowsAnyPolicy(bool)@plt>
    0x21faff6: mov    rax,QWORD PTR [r14]
    0x21faff9: mov    esi,0x2
    0x21faffe: mov    rdi,r14
    0x21fb001: call   QWORD PTR [rax+0xe8]
    0x21fb007: mov    rdi,rbx
    0x21fb00a: mov    rsi,rax
    0x21fb00d: call   1f479e0 <GameCore::Definition::GovernmentSlot::SetGovernmentSlotType(char const*)@plt>
    0x21fb012: mov    rax,QWORD PTR [r14]
    0x21fb015: mov    esi,0x3
    0x21fb01a: mov    rdi,r14
    0x21fb01d: call   QWORD PTR [rax+0xe8]
    0x21fb023: mov    rdi,rbx
    0x21fb026: mov    rsi,rax
    0x21fb029: call   1f41cc0 <GameCore::Definition::GovernmentSlot::SetName(char const*)@plt>
    0x21fb02e: mov    rax,rbx
    0x21fb031: add    rsp,0x8
    0x21fb035: pop    rbx
    0x21fb036: pop    r14
    0x21fb038: ret
    0x21fb039: mov    r14,rax
    0x21fb03c: mov    rdi,rbx
    0x21fb03f: call   1e79f60 <operator delete(void*)@plt>
    0x21fb044: mov    rdi,r14
    0x21fb047: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21faf90);
}

// XP2 pending 0x21fb050
const char * GovernmentSlotCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fb050: lea    rax,[rip+0xc407e9]        # 2e3b840 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5c20>
    0x21fb057: ret
    */
    xp2::unimplemented(0x21fb050);
}

// XP2 pending 0x21fb060
const char * GovernmentSlotCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fb060: lea    rax,[rip+0xc407fe]        # 2e3b865 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5c45>
    0x21fb067: ret
    */
    xp2::unimplemented(0x21fb060);
}

} // namespace xp2::GameCore::Definition
