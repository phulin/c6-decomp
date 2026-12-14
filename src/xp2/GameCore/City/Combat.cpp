#include "xp2/GameCore/City/Combat.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x2872030
xp2::Type<"AutoVariableString"> Combat::toString() const {
    /* XP2 assembly
    0x2872030: push   r14
    0x2872032: push   rbx
    0x2872033: push   rax
    0x2872034: mov    rbx,rsi
    0x2872037: mov    r14,rdi
    0x287203a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x287203f: mov    esi,0x80
    0x2872044: mov    rdi,r14
    0x2872047: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x287204c: mov    edx,DWORD PTR [rbx+0x8]
    0x287204f: mov    ecx,DWORD PTR [rbx+0xc]
    0x2872052: mov    r8d,DWORD PTR [rbx+0x10]
    0x2872056: movzx  r9d,BYTE PTR [rbx+0x18]
    0x287205b: lea    rsi,[rip+0x6af502]        # 2f21564 <Serialization::CurrentVersion+0x4>
    0x2872062: xor    eax,eax
    0x2872064: mov    rdi,r14
    0x2872067: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x287206c: mov    rax,r14
    0x287206f: add    rsp,0x8
    0x2872073: pop    rbx
    0x2872074: pop    r14
    0x2872076: ret
    0x2872077: mov    rbx,rax
    0x287207a: mov    rdi,r14
    0x287207d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2872082: mov    rdi,rbx
    0x2872085: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2872030);
}

// XP2 pending 0x28adcb0
Combat::Combat() {
    /* XP2 assembly
    0x28adcb0: jmp    1ee2da0 <GameCore::ParentPtr<GameCore::City::Instance>::ParentPtr()@plt>
    */
    xp2::unimplemented(0x28adcb0);
}

// XP2 pending 0x28ae750
Combat::~Combat() {
    /* XP2 assembly
    0x28ae750: jmp    1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    */
    xp2::unimplemented(0x28ae750);
}

// XP2 pending 0x28ae770
GameCore::City::Combat & Combat::operator=(GameCore::City::Combat &&) {
    /* XP2 assembly
    0x28ae770: push   r14
    0x28ae772: push   rbx
    0x28ae773: push   rax
    0x28ae774: mov    r14,rsi
    0x28ae777: mov    rbx,rdi
    0x28ae77a: call   1fb69a0 <GameCore::ParentPtr<GameCore::City::Instance>::operator=(GameCore::ParentPtr<GameCore::City::Instance> const&)@plt>
    0x28ae77f: movups xmm0,XMMWORD PTR [r14+0x8]
    0x28ae784: movups xmm1,XMMWORD PTR [r14+0x18]
    0x28ae789: movups XMMWORD PTR [rbx+0x8],xmm0
    0x28ae78d: movups XMMWORD PTR [rbx+0x18],xmm1
    0x28ae791: mov    eax,DWORD PTR [r14+0x28]
    0x28ae795: mov    DWORD PTR [rbx+0x28],eax
    0x28ae798: mov    rax,rbx
    0x28ae79b: add    rsp,0x8
    0x28ae79f: pop    rbx
    0x28ae7a0: pop    r14
    0x28ae7a2: ret
    */
    xp2::unimplemented(0x28ae770);
}

} // namespace xp2::GameCore::City
