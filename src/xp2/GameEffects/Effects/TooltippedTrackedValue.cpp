#include "xp2/GameEffects/Effects/TooltippedTrackedValue.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x243d760
TooltippedTrackedValue::~TooltippedTrackedValue() {
    /* XP2 assembly
    0x243d760: add    rdi,0x10
    0x243d764: jmp    1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    */
    xp2::unimplemented(0x243d760);
}

// XP2 pending 0x25fdfd0
TooltippedTrackedValue::TooltippedTrackedValue() {
    /* XP2 assembly
    0x25fdfd0: push   r14
    0x25fdfd2: push   rbx
    0x25fdfd3: push   rax
    0x25fdfd4: mov    DWORD PTR [rdi],0x0
    0x25fdfda: xorps  xmm0,xmm0
    0x25fdfdd: movups XMMWORD PTR [rdi+0x18],xmm0
    0x25fdfe1: movups XMMWORD PTR [rdi+0xc],xmm0
    0x25fdfe5: lea    rbx,[rdi+0x10]
    0x25fdfe9: lea    r14,[rip+0x7fed62]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x25fdff0: mov    rdi,r14
    0x25fdff3: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x25fdff8: mov    rdi,rbx
    0x25fdffb: mov    rsi,r14
    0x25fdffe: mov    rdx,rax
    0x25fe001: add    rsp,0x8
    0x25fe005: pop    rbx
    0x25fe006: pop    r14
    0x25fe008: jmp    1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    */
    xp2::unimplemented(0x25fdfd0);
}

} // namespace xp2::GameEffects::Effects
