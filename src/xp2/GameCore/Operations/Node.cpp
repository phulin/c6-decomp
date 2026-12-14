#include "xp2/GameCore/Operations/Node.hpp"

namespace xp2::GameCore::Operations {

// XP2 pending 0x2a50030
xp2::Type<"AutoVariableString"> Node::toString() const {
    /* XP2 assembly
    0x2a50030: push   r14
    0x2a50032: push   rbx
    0x2a50033: sub    rsp,0x28
    0x2a50037: mov    r14,rsi
    0x2a5003a: mov    rbx,rdi
    0x2a5003d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a50042: mov    esi,0x40
    0x2a50047: mov    rdi,rbx
    0x2a5004a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a5004f: mov    edx,DWORD PTR [r14+0x28]
    0x2a50053: lea    rsi,[rip+0x506544]        # 2f5659e <GameCore::Map::SparseComponentIDGrid_CurrentVersion+0x52>
    0x2a5005a: xor    eax,eax
    0x2a5005c: mov    rdi,rbx
    0x2a5005f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a50064: lea    rdi,[rsp+0x8]
    0x2a50069: mov    rsi,r14
    0x2a5006c: call   1ecb120 <GameCore::Operations::Operation::toString() const@plt>
    0x2a50071: lea    rsi,[rsp+0x8]
    0x2a50076: mov    rdi,rbx
    0x2a50079: call   1ef1860 <eastl::basic_string<char, eastl::allocator>::operator+=(eastl::basic_string<char, eastl::allocator> const&)@plt>
    0x2a5007e: lea    rdi,[rsp+0x8]
    0x2a50083: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a50088: mov    rax,rbx
    0x2a5008b: add    rsp,0x28
    0x2a5008f: pop    rbx
    0x2a50090: pop    r14
    0x2a50092: ret
    0x2a50093: mov    r14,rax
    0x2a50096: lea    rdi,[rsp+0x8]
    0x2a5009b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a500a0: jmp    2a500a7
    0x2a500a2: jmp    2a500a4
    0x2a500a4: mov    r14,rax
    0x2a500a7: mov    rdi,rbx
    0x2a500aa: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a500af: mov    rdi,r14
    0x2a500b2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a50030);
}

} // namespace xp2::GameCore::Operations
