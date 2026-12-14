#include "xp2/GameEffects/Requirements/CityHasGarrisonUnit.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b0cd0
const char * CityHasGarrisonUnit::GetTypeName() {
    /* XP2 assembly
    0x23b0cd0: lea    rax,[rip+0xa63287]        # 2e13f5e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x24ae>
    0x23b0cd7: ret
    */
    xp2::unimplemented(0x23b0cd0);
}

// XP2 pending 0x23b0ce0
void CityHasGarrisonUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b0ce0: ret
    */
    xp2::unimplemented(0x23b0ce0);
}

// XP2 pending 0x23b0e50
// XP2 pending 0x23b0eb0
CityHasGarrisonUnit::~CityHasGarrisonUnit() {
    /* XP2 assembly
    0x23b0e50: push   r15
    0x23b0e52: push   r14
    0x23b0e54: push   rbx
    0x23b0e55: mov    rbx,rdi
    0x23b0e58: mov    rax,QWORD PTR [rip+0x176cfe9]        # 3b1de48 <vtable for GameEffects::Requirements::CityHasGarrisonUnit+0xec2f8>
    0x23b0e5f: add    rax,0x10
    0x23b0e63: mov    QWORD PTR [rbx],rax
    0x23b0e66: lea    r14,[rbx+0x90]
    0x23b0e6d: mov    rdi,r14
    0x23b0e70: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b0e75: mov    rdi,r14
    0x23b0e78: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b0e7d: mov    rdi,rbx
    0x23b0e80: pop    rbx
    0x23b0e81: pop    r14
    0x23b0e83: pop    r15
    0x23b0e85: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b0e8a: mov    r15,rax
    0x23b0e8d: mov    rdi,r14
    0x23b0e90: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b0e95: mov    rdi,rbx
    0x23b0e98: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b0e9d: mov    rdi,r15
    0x23b0ea0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b0eb0: push   rbx
    0x23b0eb1: mov    rbx,rdi
    0x23b0eb4: call   1ef0e40 <GameEffects::Requirements::CityHasGarrisonUnit::~CityHasGarrisonUnit()@plt>
    0x23b0eb9: mov    rdi,rbx
    0x23b0ebc: pop    rbx
    0x23b0ebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b0e50);
}

} // namespace xp2::GameEffects::Requirements
