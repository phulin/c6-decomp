#include "xp2/GameCore/Unit/CombatModifiers.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x2c2c780
xp2::Type<"AutoVariableString"> CombatModifiers::toString() const {
    /* XP2 assembly
    0x2c2c780: push   rbp
    0x2c2c781: push   r15
    0x2c2c783: push   r14
    0x2c2c785: push   r13
    0x2c2c787: push   r12
    0x2c2c789: push   rbx
    0x2c2c78a: sub    rsp,0xe8
    0x2c2c791: mov    rbx,rsi
    0x2c2c794: mov    rbp,rdi
    0x2c2c797: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c2c79c: mov    esi,0x80
    0x2c2c7a1: mov    QWORD PTR [rsp],rbp
    0x2c2c7a5: mov    rdi,rbp
    0x2c2c7a8: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c2c7ad: mov    eax,DWORD PTR [rbx]
    0x2c2c7af: mov    QWORD PTR [rsp+0xa8],rax
    0x2c2c7b7: mov    edx,DWORD PTR [rbx+0x4]
    0x2c2c7ba: movzx  ecx,BYTE PTR [rbx+0x78]
    0x2c2c7be: movzx  r8d,BYTE PTR [rbx+0x79]
    0x2c2c7c3: mov    r9d,DWORD PTR [rbx+0x8]
    0x2c2c7c7: movzx  eax,BYTE PTR [rbx+0x7a]
    0x2c2c7cb: mov    QWORD PTR [rsp+0xe0],rax
    0x2c2c7d3: mov    eax,DWORD PTR [rbx+0xc]
    0x2c2c7d6: mov    QWORD PTR [rsp+0xd8],rax
    0x2c2c7de: mov    eax,DWORD PTR [rbx+0x10]
    0x2c2c7e1: mov    QWORD PTR [rsp+0xd0],rax
    0x2c2c7e9: mov    eax,DWORD PTR [rbx+0x14]
    0x2c2c7ec: mov    QWORD PTR [rsp+0xc8],rax
    0x2c2c7f4: movzx  eax,BYTE PTR [rbx+0x7b]
    0x2c2c7f8: mov    QWORD PTR [rsp+0xc0],rax
    0x2c2c800: mov    eax,DWORD PTR [rbx+0x18]
    0x2c2c803: mov    QWORD PTR [rsp+0xb8],rax
    0x2c2c80b: movzx  eax,BYTE PTR [rbx+0x7c]
    0x2c2c80f: mov    QWORD PTR [rsp+0xb0],rax
    0x2c2c817: mov    eax,DWORD PTR [rbx+0x20]
    0x2c2c81a: mov    QWORD PTR [rsp+0xa0],rax
    0x2c2c822: movzx  eax,BYTE PTR [rbx+0x7e]
    0x2c2c826: mov    QWORD PTR [rsp+0x98],rax
    0x2c2c82e: movzx  eax,BYTE PTR [rbx+0x7f]
    0x2c2c832: mov    QWORD PTR [rsp+0x90],rax
    0x2c2c83a: mov    eax,DWORD PTR [rbx+0x24]
    0x2c2c83d: mov    QWORD PTR [rsp+0x88],rax
    0x2c2c845: movzx  eax,BYTE PTR [rbx+0x7d]
    0x2c2c849: mov    QWORD PTR [rsp+0x80],rax
    0x2c2c851: mov    eax,DWORD PTR [rbx+0x1c]
    0x2c2c854: mov    QWORD PTR [rsp+0x78],rax
    0x2c2c859: mov    eax,DWORD PTR [rbx+0x28]
    0x2c2c85c: mov    QWORD PTR [rsp+0x70],rax
    0x2c2c861: movzx  eax,BYTE PTR [rbx+0x80]
    0x2c2c868: mov    QWORD PTR [rsp+0x68],rax
    0x2c2c86d: mov    eax,DWORD PTR [rbx+0x58]
    0x2c2c870: mov    QWORD PTR [rsp+0x60],rax
    0x2c2c875: mov    eax,DWORD PTR [rbx+0x5c]
    0x2c2c878: mov    QWORD PTR [rsp+0x58],rax
    0x2c2c87d: mov    eax,DWORD PTR [rbx+0x60]
    0x2c2c880: mov    QWORD PTR [rsp+0x50],rax
    0x2c2c885: mov    eax,DWORD PTR [rbx+0x2c]
    0x2c2c888: mov    QWORD PTR [rsp+0x48],rax
    0x2c2c88d: mov    eax,DWORD PTR [rbx+0x30]
    0x2c2c890: mov    QWORD PTR [rsp+0x40],rax
    0x2c2c895: mov    eax,DWORD PTR [rbx+0x34]
    0x2c2c898: mov    QWORD PTR [rsp+0x38],rax
    0x2c2c89d: mov    eax,DWORD PTR [rbx+0x38]
    0x2c2c8a0: mov    QWORD PTR [rsp+0x30],rax
    0x2c2c8a5: mov    eax,DWORD PTR [rbx+0x3c]
    0x2c2c8a8: mov    QWORD PTR [rsp+0x28],rax
    0x2c2c8ad: mov    eax,DWORD PTR [rbx+0x40]
    0x2c2c8b0: mov    QWORD PTR [rsp+0x20],rax
    0x2c2c8b5: mov    eax,DWORD PTR [rbx+0x44]
    0x2c2c8b8: mov    QWORD PTR [rsp+0x18],rax
    0x2c2c8bd: mov    eax,DWORD PTR [rbx+0x48]
    0x2c2c8c0: mov    QWORD PTR [rsp+0x10],rax
    0x2c2c8c5: movzx  eax,BYTE PTR [rbx+0x81]
    0x2c2c8cc: mov    QWORD PTR [rsp+0x8],rax
    0x2c2c8d1: mov    r13d,DWORD PTR [rbx+0x4c]
    0x2c2c8d5: mov    ebp,DWORD PTR [rbx+0x50]
    0x2c2c8d8: movzx  r14d,BYTE PTR [rbx+0x82]
    0x2c2c8e0: mov    r10d,DWORD PTR [rbx+0x68]
    0x2c2c8e4: mov    r11d,DWORD PTR [rbx+0x6c]
    0x2c2c8e8: mov    r15d,DWORD PTR [rbx+0x70]
    0x2c2c8ec: mov    r12d,DWORD PTR [rbx+0x74]
    0x2c2c8f0: mov    ebx,DWORD PTR [rbx+0x64]
    0x2c2c8f3: lea    rsi,[rip+0x345956]        # 2f72250 <typeinfo name for GameCore::Unit::Instance+0x460>
    0x2c2c8fa: mov    eax,0x0
    0x2c2c8ff: mov    rdi,QWORD PTR [rsp]
    0x2c2c903: push   rbx
    0x2c2c904: push   r12
    0x2c2c906: push   r15
    0x2c2c908: push   r11
    0x2c2c90a: push   r10
    0x2c2c90c: push   r14
    0x2c2c90e: push   rbp
    0x2c2c90f: push   r13
    0x2c2c911: push   QWORD PTR [rsp+0x48]
    0x2c2c915: push   QWORD PTR [rsp+0x58]
    0x2c2c919: push   QWORD PTR [rsp+0x68]
    0x2c2c91d: push   QWORD PTR [rsp+0x78]
    0x2c2c921: push   QWORD PTR [rsp+0x88]
    0x2c2c928: push   QWORD PTR [rsp+0x98]
    0x2c2c92f: push   QWORD PTR [rsp+0xa8]
    0x2c2c936: push   QWORD PTR [rsp+0xb8]
    0x2c2c93d: push   QWORD PTR [rsp+0xc8]
    0x2c2c944: push   QWORD PTR [rsp+0xd8]
    0x2c2c94b: push   QWORD PTR [rsp+0xe8]
    0x2c2c952: push   QWORD PTR [rsp+0xf8]
    0x2c2c959: push   QWORD PTR [rsp+0x108]
    0x2c2c960: push   QWORD PTR [rsp+0x118]
    0x2c2c967: push   QWORD PTR [rsp+0x128]
    0x2c2c96e: push   QWORD PTR [rsp+0x138]
    0x2c2c975: push   QWORD PTR [rsp+0x168]
    0x2c2c97c: push   QWORD PTR [rsp+0x150]
    0x2c2c983: push   QWORD PTR [rsp+0x160]
    0x2c2c98a: push   QWORD PTR [rsp+0x170]
    0x2c2c991: push   QWORD PTR [rsp+0x180]
    0x2c2c998: push   QWORD PTR [rsp+0x198]
    0x2c2c99f: push   QWORD PTR [rsp+0x1a8]
    0x2c2c9a6: push   QWORD PTR [rsp+0x1b8]
    0x2c2c9ad: push   QWORD PTR [rsp+0x1c8]
    0x2c2c9b4: push   QWORD PTR [rsp+0x1d8]
    0x2c2c9bb: push   QWORD PTR [rsp+0x1e8]
    0x2c2c9c2: push   QWORD PTR [rsp+0x1f8]
    0x2c2c9c9: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c2c9ce: add    rsp,0x120
    0x2c2c9d5: mov    rax,QWORD PTR [rsp]
    0x2c2c9d9: add    rsp,0xe8
    0x2c2c9e0: pop    rbx
    0x2c2c9e1: pop    r12
    0x2c2c9e3: pop    r13
    0x2c2c9e5: pop    r14
    0x2c2c9e7: pop    r15
    0x2c2c9e9: pop    rbp
    0x2c2c9ea: ret
    0x2c2c9eb: mov    rbx,rax
    0x2c2c9ee: mov    rdi,QWORD PTR [rsp]
    0x2c2c9f2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c2c9f7: mov    rdi,rbx
    0x2c2c9fa: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c2c780);
}

} // namespace xp2::GameCore::Unit
