#include "xp2/GameCore/Barbarian/CampLocation.hpp"

namespace xp2::GameCore::Barbarian {

// XP2 pending 0x2833270
xp2::Type<"AutoVariableString"> CampLocation::toString() const {
    /* XP2 assembly
    0x2833270: push   r14
    0x2833272: push   rbx
    0x2833273: push   rax
    0x2833274: mov    r14,rsi
    0x2833277: mov    rbx,rdi
    0x283327a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x283327f: mov    esi,0x100
    0x2833284: mov    rdi,rbx
    0x2833287: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x283328c: mov    edx,DWORD PTR [r14]
    0x283328f: lea    rsi,[rip+0x6e6ba9]        # 2f19e3f <typeinfo name for std::__1::__function::__base<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>+0x2cf>
    0x2833296: xor    eax,eax
    0x2833298: mov    rdi,rbx
    0x283329b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28332a0: mov    rax,rbx
    0x28332a3: add    rsp,0x8
    0x28332a7: pop    rbx
    0x28332a8: pop    r14
    0x28332aa: ret
    0x28332ab: mov    r14,rax
    0x28332ae: mov    rdi,rbx
    0x28332b1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28332b6: mov    rdi,r14
    0x28332b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2833270);
}

// XP2 pending 0x28337f0
GameCore::Barbarian::CampLocation & CampLocation::operator=(const GameCore::Barbarian::CampLocation & rhs) {
    /* XP2 assembly
    0x28337f0: mov    eax,DWORD PTR [rsi]
    0x28337f2: mov    DWORD PTR [rdi],eax
    0x28337f4: mov    rax,rdi
    0x28337f7: ret
    */
    xp2::unimplemented(0x28337f0);
}

// XP2 pending 0x2839610
GameCore::Barbarian::CampLocation & CampLocation::operator=(GameCore::Barbarian::CampLocation && rhs) {
    /* XP2 assembly
    0x2839610: mov    eax,DWORD PTR [rsi]
    0x2839612: mov    DWORD PTR [rdi],eax
    0x2839614: mov    rax,rdi
    0x2839617: ret
    */
    xp2::unimplemented(0x2839610);
}

} // namespace xp2::GameCore::Barbarian
