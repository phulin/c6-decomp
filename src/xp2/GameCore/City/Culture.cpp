#include "xp2/GameCore/City/Culture.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x2882430
xp2::Type<"AutoVariableString"> Culture::toString() const {
    /* XP2 assembly
    0x2882430: push   r14
    0x2882432: push   rbx
    0x2882433: push   rax
    0x2882434: mov    rbx,rsi
    0x2882437: mov    r14,rdi
    0x288243a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x288243f: mov    esi,0x40
    0x2882444: mov    rdi,r14
    0x2882447: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x288244c: lea    rdi,[rbx+0x8]
    0x2882450: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2882455: mov    edx,eax
    0x2882457: mov    ecx,DWORD PTR [rbx+0xc]
    0x288245a: mov    r8d,DWORD PTR [rbx+0x10]
    0x288245e: mov    r9d,DWORD PTR [rbx+0x14]
    0x2882462: mov    eax,DWORD PTR [rbx+0x1c]
    0x2882465: mov    DWORD PTR [rsp],eax
    0x2882468: lea    rsi,[rip+0x69fcc2]        # 2f22131 <typeinfo name for GameCore::City::Culture::AnnexPlot(GameCore::PlotCoord)::$_2+0x51>
    0x288246f: xor    eax,eax
    0x2882471: mov    rdi,r14
    0x2882474: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2882479: mov    rax,r14
    0x288247c: add    rsp,0x8
    0x2882480: pop    rbx
    0x2882481: pop    r14
    0x2882483: ret
    0x2882484: mov    rbx,rax
    0x2882487: mov    rdi,r14
    0x288248a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x288248f: mov    rdi,rbx
    0x2882492: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2882430);
}

} // namespace xp2::GameCore::City
