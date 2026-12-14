#include "xp2/GameCore/SharedParameters/SingleLocation.hpp"

namespace xp2::GameCore::SharedParameters {

// XP2 pending 0x2d51df0
xp2::Type<"AutoVariableString"> SingleLocation::toString() const {
    /* XP2 assembly
    0x2d51df0: push   r14
    0x2d51df2: push   rbx
    0x2d51df3: push   rax
    0x2d51df4: mov    rbx,rsi
    0x2d51df7: mov    r14,rdi
    0x2d51dfa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2d51dff: mov    esi,0x80
    0x2d51e04: mov    rdi,r14
    0x2d51e07: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d51e0c: mov    r8d,DWORD PTR [rbx+0x8]
    0x2d51e10: mov    edx,DWORD PTR [rbx+0xc]
    0x2d51e13: mov    ecx,DWORD PTR [rbx+0x10]
    0x2d51e16: lea    rsi,[rip+0x23711d]        # 2f88f3a <typeinfo name for GameCore::SharedParameters::SingleUnit+0x2a>
    0x2d51e1d: xor    eax,eax
    0x2d51e1f: mov    rdi,r14
    0x2d51e22: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2d51e27: mov    rax,r14
    0x2d51e2a: add    rsp,0x8
    0x2d51e2e: pop    rbx
    0x2d51e2f: pop    r14
    0x2d51e31: ret
    0x2d51e32: mov    rbx,rax
    0x2d51e35: mov    rdi,r14
    0x2d51e38: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d51e3d: mov    rdi,rbx
    0x2d51e40: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d51df0);
}

// XP2 pending 0x2d52030
SingleLocation::~SingleLocation() {
    /* XP2 assembly
    0x2d52030: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d52030);
}

// XP2 pending 0x2d7e580
SingleLocation::SingleLocation() {
    /* XP2 assembly
    0x2d7e580: push   rbx
    0x2d7e581: mov    rbx,rdi
    0x2d7e584: lea    rdi,[rbx+0xc]
    0x2d7e588: call   1faf990 <GameCore::SharedParameters::Location0::Location0()@plt>
    0x2d7e58d: mov    rdi,rbx
    0x2d7e590: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x2d7e595: mov    rax,QWORD PTR [rip+0xd8d2f4]        # 3b0b890 <vtable for GameCore::SharedParameters::SingleLocation+0x14688>
    0x2d7e59c: add    rax,0x10
    0x2d7e5a0: mov    QWORD PTR [rbx],rax
    0x2d7e5a3: pop    rbx
    0x2d7e5a4: ret
    */
    xp2::unimplemented(0x2d7e580);
}

} // namespace xp2::GameCore::SharedParameters
