#include "xp2/GameCore/Unit/Operations/Node.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2bea5d0
GameCore::Unit::Operations::Node & Node::operator=(GameCore::Unit::Operations::Node &&) {
    /* XP2 assembly
    0x2bea5d0: push   r14
    0x2bea5d2: push   rbx
    0x2bea5d3: push   rax
    0x2bea5d4: mov    r14,rsi
    0x2bea5d7: mov    rbx,rdi
    0x2bea5da: call   1e5a040 <GameCore::Unit::Operations::Operation::operator=(GameCore::Unit::Operations::Operation&&)@plt>
    0x2bea5df: mov    rax,QWORD PTR [r14+0x1c]
    0x2bea5e3: mov    QWORD PTR [rbx+0x1c],rax
    0x2bea5e7: mov    eax,DWORD PTR [r14+0x24]
    0x2bea5eb: mov    DWORD PTR [rbx+0x24],eax
    0x2bea5ee: mov    rax,rbx
    0x2bea5f1: add    rsp,0x8
    0x2bea5f5: pop    rbx
    0x2bea5f6: pop    r14
    0x2bea5f8: ret
    */
    xp2::unimplemented(0x2bea5d0);
}

// XP2 pending 0x2c3eef0
Node::Node(GameCore::Unit::Operations::Node &&) {
    /* XP2 assembly
    0x2c3eef0: push   r14
    0x2c3eef2: push   rbx
    0x2c3eef3: push   rax
    0x2c3eef4: mov    rbx,rsi
    0x2c3eef7: mov    r14,rdi
    0x2c3eefa: call   1e5a990 <GameCore::Unit::Operations::Operation::Operation(GameCore::Unit::Operations::Operation&&)@plt>
    0x2c3eeff: mov    eax,DWORD PTR [rbx+0x24]
    0x2c3ef02: mov    DWORD PTR [r14+0x24],eax
    0x2c3ef06: mov    rax,QWORD PTR [rbx+0x1c]
    0x2c3ef0a: mov    QWORD PTR [r14+0x1c],rax
    0x2c3ef0e: add    rsp,0x8
    0x2c3ef12: pop    rbx
    0x2c3ef13: pop    r14
    0x2c3ef15: ret
    */
    xp2::unimplemented(0x2c3eef0);
}

// XP2 pending 0x2da4200
Node::Node(const GameCore::Unit::Operations::Node &) {
    /* XP2 assembly
    0x2da4200: push   r14
    0x2da4202: push   rbx
    0x2da4203: push   rax
    0x2da4204: mov    rbx,rsi
    0x2da4207: mov    r14,rdi
    0x2da420a: call   1eb11e0 <GameCore::Unit::Operations::Operation::Operation(GameCore::Unit::Operations::Operation const&)@plt>
    0x2da420f: mov    eax,DWORD PTR [rbx+0x24]
    0x2da4212: mov    DWORD PTR [r14+0x24],eax
    0x2da4216: mov    rax,QWORD PTR [rbx+0x1c]
    0x2da421a: mov    QWORD PTR [r14+0x1c],rax
    0x2da421e: add    rsp,0x8
    0x2da4222: pop    rbx
    0x2da4223: pop    r14
    0x2da4225: ret
    */
    xp2::unimplemented(0x2da4200);
}

// XP2 pending 0x2da6a40
xp2::Type<"AutoVariableString"> Node::toString() const {
    /* XP2 assembly
    0x2da6a40: push   r14
    0x2da6a42: push   rbx
    0x2da6a43: sub    rsp,0x28
    0x2da6a47: mov    r14,rsi
    0x2da6a4a: mov    rbx,rdi
    0x2da6a4d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2da6a52: mov    esi,0x40
    0x2da6a57: mov    rdi,rbx
    0x2da6a5a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2da6a5f: mov    edx,DWORD PTR [r14+0x1c]
    0x2da6a63: lea    rsi,[rip+0x1f0198]        # 2f96c02 <Serialization::CurrentVersion+0x36>
    0x2da6a6a: xor    eax,eax
    0x2da6a6c: mov    rdi,rbx
    0x2da6a6f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2da6a74: lea    rdi,[rsp+0x8]
    0x2da6a79: mov    rsi,r14
    0x2da6a7c: call   1e07d60 <GameCore::Unit::Operations::Operation::toString() const@plt>
    0x2da6a81: lea    rsi,[rsp+0x8]
    0x2da6a86: mov    rdi,rbx
    0x2da6a89: call   1ef1860 <eastl::basic_string<char, eastl::allocator>::operator+=(eastl::basic_string<char, eastl::allocator> const&)@plt>
    0x2da6a8e: lea    rdi,[rsp+0x8]
    0x2da6a93: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2da6a98: mov    rax,rbx
    0x2da6a9b: add    rsp,0x28
    0x2da6a9f: pop    rbx
    0x2da6aa0: pop    r14
    0x2da6aa2: ret
    0x2da6aa3: mov    r14,rax
    0x2da6aa6: lea    rdi,[rsp+0x8]
    0x2da6aab: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2da6ab0: jmp    2da6ab7
    0x2da6ab2: jmp    2da6ab4
    0x2da6ab4: mov    r14,rax
    0x2da6ab7: mov    rdi,rbx
    0x2da6aba: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2da6abf: mov    rdi,r14
    0x2da6ac2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2da6a40);
}

// XP2 pending 0x2dba540
GameCore::Unit::Operations::Node & Node::operator=(const GameCore::Unit::Operations::Node &) {
    /* XP2 assembly
    0x2dba540: push   r14
    0x2dba542: push   rbx
    0x2dba543: push   rax
    0x2dba544: mov    r14,rsi
    0x2dba547: mov    rbx,rdi
    0x2dba54a: call   1f153d0 <GameCore::Unit::Operations::Operation::operator=(GameCore::Unit::Operations::Operation const&)@plt>
    0x2dba54f: mov    rax,QWORD PTR [r14+0x1c]
    0x2dba553: mov    QWORD PTR [rbx+0x1c],rax
    0x2dba557: mov    eax,DWORD PTR [r14+0x24]
    0x2dba55b: mov    DWORD PTR [rbx+0x24],eax
    0x2dba55e: mov    rax,rbx
    0x2dba561: add    rsp,0x8
    0x2dba565: pop    rbx
    0x2dba566: pop    r14
    0x2dba568: ret
    */
    xp2::unimplemented(0x2dba540);
}

} // namespace xp2::GameCore::Unit::Operations
