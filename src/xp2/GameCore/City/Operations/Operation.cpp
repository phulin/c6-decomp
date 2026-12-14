#include "xp2/GameCore/City/Operations/Operation.hpp"

namespace xp2::GameCore::City::Operations {

// XP2 pending 0x1fe4b60
Operation::~Operation() {
    /* XP2 assembly
    0x1fe4b60: add    rdi,0x8
    0x1fe4b64: jmp    1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    */
    xp2::unimplemented(0x1fe4b60);
}

// XP2 pending 0x2824260
xp2::Type<"AutoVariableString"> Operation::toString() const {
    /* XP2 assembly
    0x2824260: push   r14
    0x2824262: push   rbx
    0x2824263: sub    rsp,0x28
    0x2824267: mov    rbx,rsi
    0x282426a: mov    r14,rdi
    0x282426d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2824272: mov    esi,0x100
    0x2824277: mov    rdi,r14
    0x282427a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x282427f: mov    edx,DWORD PTR [rbx]
    0x2824281: mov    ecx,DWORD PTR [rbx+0x4]
    0x2824284: mov    r8d,DWORD PTR [rbx+0x18]
    0x2824288: lea    rsi,[rip+0x6f4e76]        # 2f19105 <typeinfo name for GameCore::City::Operations::Manager+0x25>
    0x282428f: xor    eax,eax
    0x2824291: mov    rdi,r14
    0x2824294: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2824299: mov    rsi,QWORD PTR [rbx+0x8]
    0x282429d: test   rsi,rsi
    0x28242a0: je     28242c4
    0x28242a2: mov    rax,QWORD PTR [rsi]
    0x28242a5: lea    rdi,[rsp+0x8]
    0x28242aa: call   QWORD PTR [rax+0x30]
    0x28242ad: lea    rsi,[rsp+0x8]
    0x28242b2: mov    rdi,r14
    0x28242b5: call   1ef1860 <eastl::basic_string<char, eastl::allocator>::operator+=(eastl::basic_string<char, eastl::allocator> const&)@plt>
    0x28242ba: lea    rdi,[rsp+0x8]
    0x28242bf: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28242c4: mov    rax,r14
    0x28242c7: add    rsp,0x28
    0x28242cb: pop    rbx
    0x28242cc: pop    r14
    0x28242ce: ret
    0x28242cf: mov    rbx,rax
    0x28242d2: lea    rdi,[rsp+0x8]
    0x28242d7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28242dc: jmp    28242e3
    0x28242de: jmp    28242e0
    0x28242e0: mov    rbx,rax
    0x28242e3: mov    rdi,r14
    0x28242e6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28242eb: mov    rdi,rbx
    0x28242ee: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2824260);
}

} // namespace xp2::GameCore::City::Operations
