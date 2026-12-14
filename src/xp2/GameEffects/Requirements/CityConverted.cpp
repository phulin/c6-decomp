#include "xp2/GameEffects/Requirements/CityConverted.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b0020
void CityConverted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b0020: ret
    */
    xp2::unimplemented(0x23b0020);
}

// XP2 pending 0x23b00e0
// XP2 pending 0x23b0140
CityConverted::~CityConverted() {
    /* XP2 assembly
    0x23b00e0: push   r15
    0x23b00e2: push   r14
    0x23b00e4: push   rbx
    0x23b00e5: mov    rbx,rdi
    0x23b00e8: mov    rax,QWORD PTR [rip+0x175b829]        # 3b0b918 <vtable for GameEffects::Requirements::CityConverted+0xda038>
    0x23b00ef: add    rax,0x10
    0x23b00f3: mov    QWORD PTR [rbx],rax
    0x23b00f6: lea    r14,[rbx+0x88]
    0x23b00fd: mov    rdi,r14
    0x23b0100: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b0105: mov    rdi,r14
    0x23b0108: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b010d: mov    rdi,rbx
    0x23b0110: pop    rbx
    0x23b0111: pop    r14
    0x23b0113: pop    r15
    0x23b0115: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b011a: mov    r15,rax
    0x23b011d: mov    rdi,r14
    0x23b0120: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b0125: mov    rdi,rbx
    0x23b0128: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b012d: mov    rdi,r15
    0x23b0130: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b0140: push   rbx
    0x23b0141: mov    rbx,rdi
    0x23b0144: call   1ec90d0 <GameEffects::Requirements::CityConverted::~CityConverted()@plt>
    0x23b0149: mov    rdi,rbx
    0x23b014c: pop    rbx
    0x23b014d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b00e0);
}

} // namespace xp2::GameEffects::Requirements
