#include "xp2/GameCore/Unit/Sight/PlotEntry.hpp"

namespace xp2::GameCore::Unit::Sight {

// XP2 pending 0x2c38670
PlotEntry::PlotEntry() {
    /* XP2 assembly
    0x2c38670: ret
    */
    xp2::unimplemented(0x2c38670);
}

// XP2 pending 0x2c45990
xp2::Type<"AutoVariableString"> PlotEntry::toString() const {
    /* XP2 assembly
    0x2c45990: push   r14
    0x2c45992: push   rbx
    0x2c45993: push   rax
    0x2c45994: mov    r14,rsi
    0x2c45997: mov    rbx,rdi
    0x2c4599a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c4599f: mov    esi,0x40
    0x2c459a4: mov    rdi,rbx
    0x2c459a7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c459ac: mov    edx,DWORD PTR [r14]
    0x2c459af: mov    ecx,DWORD PTR [r14+0x4]
    0x2c459b3: lea    rsi,[rip+0x32dcd2]        # 2f7368c <typeinfo name for GameCore::Unit::RockBand::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const::$_0+0x25c>
    0x2c459ba: xor    eax,eax
    0x2c459bc: mov    rdi,rbx
    0x2c459bf: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c459c4: mov    rax,rbx
    0x2c459c7: add    rsp,0x8
    0x2c459cb: pop    rbx
    0x2c459cc: pop    r14
    0x2c459ce: ret
    0x2c459cf: mov    r14,rax
    0x2c459d2: mov    rdi,rbx
    0x2c459d5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c459da: mov    rdi,r14
    0x2c459dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c45990);
}

} // namespace xp2::GameCore::Unit::Sight
