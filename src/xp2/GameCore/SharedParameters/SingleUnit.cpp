#include "xp2/GameCore/SharedParameters/SingleUnit.hpp"

namespace xp2::GameCore::SharedParameters {

// XP2 pending 0x2d51f40
xp2::Type<"AutoVariableString"> SingleUnit::toString() const {
    /* XP2 assembly
    0x2d51f40: push   rbp
    0x2d51f41: push   r15
    0x2d51f43: push   r14
    0x2d51f45: push   rbx
    0x2d51f46: push   rax
    0x2d51f47: mov    r14,rsi
    0x2d51f4a: mov    r15,rdi
    0x2d51f4d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2d51f52: mov    esi,0x80
    0x2d51f57: mov    rdi,r15
    0x2d51f5a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d51f5f: lea    rbx,[r14+0x10]
    0x2d51f63: mov    rdi,rbx
    0x2d51f66: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d51f6b: mov    ebp,eax
    0x2d51f6d: mov    rdi,rbx
    0x2d51f70: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d51f75: mov    ecx,eax
    0x2d51f77: mov    r8d,DWORD PTR [r14+0x8]
    0x2d51f7b: lea    rsi,[rip+0x236fd6]        # 2f88f58 <typeinfo name for GameCore::SharedParameters::SingleUnit+0x48>
    0x2d51f82: xor    eax,eax
    0x2d51f84: mov    rdi,r15
    0x2d51f87: mov    edx,ebp
    0x2d51f89: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2d51f8e: mov    rax,r15
    0x2d51f91: add    rsp,0x8
    0x2d51f95: pop    rbx
    0x2d51f96: pop    r14
    0x2d51f98: pop    r15
    0x2d51f9a: pop    rbp
    0x2d51f9b: ret
    0x2d51f9c: mov    rbx,rax
    0x2d51f9f: mov    rdi,r15
    0x2d51fa2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d51fa7: mov    rdi,rbx
    0x2d51faa: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d51f40);
}

// XP2 pending 0x2d52040
SingleUnit::~SingleUnit() {
    /* XP2 assembly
    0x2d52040: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d52040);
}

} // namespace xp2::GameCore::SharedParameters
