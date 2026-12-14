#include "xp2/GameEffects/Requirements/CityHasHighAdjacencyDistrict.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b1b60
const char * CityHasHighAdjacencyDistrict::GetTypeName() {
    /* XP2 assembly
    0x23b1b60: lea    rax,[rip+0xa62438]        # 2e13f9f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x24ef>
    0x23b1b67: ret
    */
    xp2::unimplemented(0x23b1b60);
}

// XP2 pending 0x23b1b70
void CityHasHighAdjacencyDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b1b70: ret
    */
    xp2::unimplemented(0x23b1b70);
}

// XP2 pending 0x23b1db0
// XP2 pending 0x23b1e30
CityHasHighAdjacencyDistrict::~CityHasHighAdjacencyDistrict() {
    /* XP2 assembly
    0x23b1db0: push   r15
    0x23b1db2: push   r14
    0x23b1db4: push   rbx
    0x23b1db5: mov    r15,rdi
    0x23b1db8: mov    rax,QWORD PTR [rip+0x1767139]        # 3b18ef8 <vtable for GameEffects::Requirements::CityHasHighAdjacencyDistrict+0xe7138>
    0x23b1dbf: add    rax,0x10
    0x23b1dc3: mov    QWORD PTR [r15],rax
    0x23b1dc6: lea    r14,[r15+0x98]
    0x23b1dcd: mov    rdi,r14
    0x23b1dd0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b1dd5: lea    rbx,[r15+0xa8]
    0x23b1ddc: mov    rdi,rbx
    0x23b1ddf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b1de4: mov    rdi,rbx
    0x23b1de7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b1dec: mov    rdi,r14
    0x23b1def: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b1df4: mov    rdi,r15
    0x23b1df7: pop    rbx
    0x23b1df8: pop    r14
    0x23b1dfa: pop    r15
    0x23b1dfc: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b1e01: mov    rbx,rax
    0x23b1e04: lea    rdi,[r15+0xa8]
    0x23b1e0b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b1e10: mov    rdi,r14
    0x23b1e13: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b1e18: mov    rdi,r15
    0x23b1e1b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b1e20: mov    rdi,rbx
    0x23b1e23: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b1e30: push   rbx
    0x23b1e31: mov    rbx,rdi
    0x23b1e34: call   1fa9120 <GameEffects::Requirements::CityHasHighAdjacencyDistrict::~CityHasHighAdjacencyDistrict()@plt>
    0x23b1e39: mov    rdi,rbx
    0x23b1e3c: pop    rbx
    0x23b1e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b1db0);
}

} // namespace xp2::GameEffects::Requirements
