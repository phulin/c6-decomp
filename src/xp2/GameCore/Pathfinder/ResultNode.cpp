#include "xp2/GameCore/Pathfinder/ResultNode.hpp"

namespace xp2::GameCore::Pathfinder {

// XP2 pending 0x26b0b90
GameCore::Pathfinder::ResultNode & ResultNode::operator=(const GameCore::Pathfinder::ResultNode &) {
    /* XP2 assembly
    0x26b0b90: push   r14
    0x26b0b92: push   rbx
    0x26b0b93: push   rax
    0x26b0b94: mov    r14,rsi
    0x26b0b97: mov    rbx,rdi
    0x26b0b9a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x26b0b9f: mov    rax,QWORD PTR [r14+0x4]
    0x26b0ba3: mov    QWORD PTR [rbx+0x4],rax
    0x26b0ba7: mov    eax,DWORD PTR [r14+0xc]
    0x26b0bab: mov    DWORD PTR [rbx+0xc],eax
    0x26b0bae: mov    rax,rbx
    0x26b0bb1: add    rsp,0x8
    0x26b0bb5: pop    rbx
    0x26b0bb6: pop    r14
    0x26b0bb8: ret
    */
    xp2::unimplemented(0x26b0b90);
}

// XP2 pending 0x26b17a0
ResultNode::ResultNode(GameCore::Pathfinder::ResultNode &&) {
    /* XP2 assembly
    0x26b17a0: push   r14
    0x26b17a2: push   rbx
    0x26b17a3: push   rax
    0x26b17a4: mov    rbx,rsi
    0x26b17a7: mov    r14,rdi
    0x26b17aa: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26b17af: mov    eax,DWORD PTR [rbx+0xc]
    0x26b17b2: mov    DWORD PTR [r14+0xc],eax
    0x26b17b6: mov    rax,QWORD PTR [rbx+0x4]
    0x26b17ba: mov    QWORD PTR [r14+0x4],rax
    0x26b17be: add    rsp,0x8
    0x26b17c2: pop    rbx
    0x26b17c3: pop    r14
    0x26b17c5: ret
    */
    xp2::unimplemented(0x26b17a0);
}

// XP2 pending 0x2a539b0
xp2::Type<"AutoVariableString"> ResultNode::toString() const {
    /* XP2 assembly
    0x2a539b0: push   rbp
    0x2a539b1: push   r15
    0x2a539b3: push   r14
    0x2a539b5: push   r12
    0x2a539b7: push   rbx
    0x2a539b8: mov    rbx,rsi
    0x2a539bb: mov    r14,rdi
    0x2a539be: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a539c3: mov    esi,0x80
    0x2a539c8: mov    rdi,r14
    0x2a539cb: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a539d0: movsx  r15d,WORD PTR [rbx+0xc]
    0x2a539d5: movsx  r12d,WORD PTR [rbx+0xe]
    0x2a539da: mov    ebp,DWORD PTR [rbx+0x8]
    0x2a539dd: mov    rdi,rbx
    0x2a539e0: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2a539e5: cvtss2sd xmm0,xmm0
    0x2a539e9: mov    r9d,DWORD PTR [rbx+0x4]
    0x2a539ed: lea    rsi,[rip+0x502d2d]        # 2f56721 <typeinfo name for GameCore::Pathfinder::Instance+0x21>
    0x2a539f4: mov    al,0x1
    0x2a539f6: mov    rdi,r14
    0x2a539f9: mov    edx,r15d
    0x2a539fc: mov    ecx,r12d
    0x2a539ff: mov    r8d,ebp
    0x2a53a02: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a53a07: mov    rax,r14
    0x2a53a0a: pop    rbx
    0x2a53a0b: pop    r12
    0x2a53a0d: pop    r14
    0x2a53a0f: pop    r15
    0x2a53a11: pop    rbp
    0x2a53a12: ret
    0x2a53a13: mov    rbx,rax
    0x2a53a16: mov    rdi,r14
    0x2a53a19: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a53a1e: mov    rdi,rbx
    0x2a53a21: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a539b0);
}

// XP2 pending 0x2c05060
ResultNode::ResultNode(const GameCore::Pathfinder::ResultNode &) {
    /* XP2 assembly
    0x2c05060: push   r14
    0x2c05062: push   rbx
    0x2c05063: push   rax
    0x2c05064: mov    rbx,rsi
    0x2c05067: mov    r14,rdi
    0x2c0506a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2c0506f: mov    eax,DWORD PTR [rbx+0xc]
    0x2c05072: mov    DWORD PTR [r14+0xc],eax
    0x2c05076: mov    rax,QWORD PTR [rbx+0x4]
    0x2c0507a: mov    QWORD PTR [r14+0x4],rax
    0x2c0507e: add    rsp,0x8
    0x2c05082: pop    rbx
    0x2c05083: pop    r14
    0x2c05085: ret
    */
    xp2::unimplemented(0x2c05060);
}

} // namespace xp2::GameCore::Pathfinder
