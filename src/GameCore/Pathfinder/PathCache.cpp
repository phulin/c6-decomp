#include "GameCore/Pathfinder/PathCache.hpp"

namespace GameCore::Pathfinder {

// XP2 pending 0x2a539b0
AutoVariableString ResultNode::toString() const {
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
    ::xp2::unimplemented(0x2a539b0);
}

// XP2 pending 0x2a53a30
AutoVariableString ResultNodeArray::toString() const {
    /* XP2 assembly
    0x2a53a30: push   r14
    0x2a53a32: push   rbx
    0x2a53a33: push   rax
    0x2a53a34: mov    r14,rsi
    0x2a53a37: mov    rbx,rdi
    0x2a53a3a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a53a3f: mov    rdi,rbx
    0x2a53a42: mov    rsi,r14
    0x2a53a45: call   1ee59d0 <AutoVariableString& AutoVariable::toStringVec<GameCore::Pathfinder::ResultNodeArray>(AutoVariableString&, GameCore::Pathfinder::ResultNodeArray const&)@plt>
    0x2a53a4a: mov    rax,rbx
    0x2a53a4d: add    rsp,0x8
    0x2a53a51: pop    rbx
    0x2a53a52: pop    r14
    0x2a53a54: ret
    0x2a53a55: mov    r14,rax
    0x2a53a58: mov    rdi,rbx
    0x2a53a5b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a53a60: mov    rdi,r14
    0x2a53a63: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2a53a30);
}

ResultNode::ResultNode(std::int32_t moves, std::int32_t turns, std::int32_t mask,
         std::int16_t column, std::int16_t row)
    : data1_q8(moves), data2(turns), flags(mask), x(column), y(row) {}

} // namespace GameCore::Pathfinder
