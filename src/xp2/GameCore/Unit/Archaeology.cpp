#include "xp2/GameCore/Unit/Archaeology.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x2c12520
xp2::Type<"AutoVariableString"> Archaeology::toString() const {
    /* XP2 assembly
    0x2c12520: push   r14
    0x2c12522: push   rbx
    0x2c12523: push   rax
    0x2c12524: mov    rbx,rsi
    0x2c12527: mov    r14,rdi
    0x2c1252a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c1252f: mov    esi,0x200
    0x2c12534: mov    rdi,r14
    0x2c12537: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c1253c: mov    edx,DWORD PTR [rbx+0x8]
    0x2c1253f: mov    ecx,DWORD PTR [rbx+0xc]
    0x2c12542: mov    r8d,DWORD PTR [rbx+0x10]
    0x2c12546: mov    r9d,DWORD PTR [rbx+0x14]
    0x2c1254a: movzx  r10d,BYTE PTR [rbx+0x18]
    0x2c1254f: movzx  ebx,BYTE PTR [rbx+0x19]
    0x2c12553: lea    rsi,[rip+0x35e49f]        # 2f709f9 <typeinfo name for GameCore::Unit::Archaeology::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const::$_0+0x99>
    0x2c1255a: mov    eax,0x0
    0x2c1255f: mov    rdi,r14
    0x2c12562: push   rbx
    0x2c12563: push   r10
    0x2c12565: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c1256a: add    rsp,0x10
    0x2c1256e: mov    rax,r14
    0x2c12571: add    rsp,0x8
    0x2c12575: pop    rbx
    0x2c12576: pop    r14
    0x2c12578: ret
    0x2c12579: mov    rbx,rax
    0x2c1257c: mov    rdi,r14
    0x2c1257f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c12584: mov    rdi,rbx
    0x2c12587: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c12520);
}

} // namespace xp2::GameCore::Unit
