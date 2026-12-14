#include "xp2/GameCore/Game/Climate/CarbonSequestered.hpp"

namespace xp2::GameCore::Game::Climate {

// XP2 pending 0x2975050
xp2::Type<"AutoVariableString"> CarbonSequestered::toString() const {
    /* XP2 assembly
    0x2975050: push   r14
    0x2975052: push   rbx
    0x2975053: push   rax
    0x2975054: mov    r14,rsi
    0x2975057: mov    rbx,rdi
    0x297505a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x297505f: mov    esi,0x100
    0x2975064: mov    rdi,rbx
    0x2975067: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x297506c: mov    edx,DWORD PTR [r14]
    0x297506f: mov    ecx,DWORD PTR [r14+0x4]
    0x2975073: lea    rsi,[rip+0x5c1fe2]        # 2f3705c <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x81c>
    0x297507a: xor    eax,eax
    0x297507c: mov    rdi,rbx
    0x297507f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2975084: mov    rax,rbx
    0x2975087: add    rsp,0x8
    0x297508b: pop    rbx
    0x297508c: pop    r14
    0x297508e: ret
    0x297508f: mov    r14,rax
    0x2975092: mov    rdi,rbx
    0x2975095: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x297509a: mov    rdi,r14
    0x297509d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2975050);
}

} // namespace xp2::GameCore::Game::Climate
