#include "GameCore/City/Citizens.hpp"
#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::City {

// XP2 pending 0x286fd20
AutoVariableString Citizens::toString() const {
    /* XP2 assembly
    0x286fd20: push   r14
    0x286fd22: push   rbx
    0x286fd23: push   rax
    0x286fd24: mov    r14,rsi
    0x286fd27: mov    rbx,rdi
    0x286fd2a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x286fd2f: mov    esi,0x40
    0x286fd34: mov    rdi,rbx
    0x286fd37: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x286fd3c: mov    edx,DWORD PTR [r14+0x68]
    0x286fd40: mov    ecx,DWORD PTR [r14+0x6c]
    0x286fd44: lea    rsi,[rip+0x6b176b]        # 2f214b6 <typeinfo name for GameCore::City::Citizens::TryAssignAllWorkers(bool)::$_0+0x36>
    0x286fd4b: xor    eax,eax
    0x286fd4d: mov    rdi,rbx
    0x286fd50: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x286fd55: lea    rsi,[rip+0x6b1795]        # 2f214f1 <typeinfo name for GameCore::City::Citizens::TryAssignAllWorkers(bool)::$_0+0x71>
    0x286fd5c: mov    rdi,rbx
    0x286fd5f: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x286fd64: lea    rsi,[r14+0x8]
    0x286fd68: mov    rdi,rbx
    0x286fd6b: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x286fd70: lea    rsi,[rip+0x6b178d]        # 2f21504 <typeinfo name for GameCore::City::Citizens::TryAssignAllWorkers(bool)::$_0+0x84>
    0x286fd77: mov    rdi,rbx
    0x286fd7a: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x286fd7f: add    r14,0x20
    0x286fd83: mov    rdi,rbx
    0x286fd86: mov    rsi,r14
    0x286fd89: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x286fd8e: mov    rax,rbx
    0x286fd91: add    rsp,0x8
    0x286fd95: pop    rbx
    0x286fd96: pop    r14
    0x286fd98: ret
    0x286fd99: mov    r14,rax
    0x286fd9c: mov    rdi,rbx
    0x286fd9f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x286fda4: mov    rdi,r14
    0x286fda7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x286fd20);
}

} // namespace GameCore::City
