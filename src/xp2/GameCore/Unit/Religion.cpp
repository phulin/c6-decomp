#include "xp2/GameCore/Unit/Religion.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x2c43e30
Religion::Religion() {
    /* XP2 assembly
    0x2c43e30: push   r14
    0x2c43e32: push   rbx
    0x2c43e33: push   rax
    0x2c43e34: mov    rbx,rdi
    0x2c43e37: call   1f3cae0 <GameCore::ParentPtr<GameCore::Unit::Instance>::ParentPtr()@plt>
    0x2c43e3c: lea    rdi,[rbx+0x40]
    0x2c43e40: call   1ea9620 <eastl::vector<GameCore::Unit::InitiationYieldPopulation, eastl::allocator>::vector()@plt>
    0x2c43e45: add    rsp,0x8
    0x2c43e49: pop    rbx
    0x2c43e4a: pop    r14
    0x2c43e4c: ret
    0x2c43e4d: mov    r14,rax
    0x2c43e50: mov    rdi,rbx
    0x2c43e53: call   1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    0x2c43e58: mov    rdi,r14
    0x2c43e5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c43e30);
}

// XP2 pending 0x2c43e60
Religion::~Religion() {
    /* XP2 assembly
    0x2c43e60: push   rbx
    0x2c43e61: mov    rbx,rdi
    0x2c43e64: lea    rdi,[rbx+0x40]
    0x2c43e68: call   1fa6570 <eastl::vector<GameCore::Unit::InitiationYieldPopulation, eastl::allocator>::~vector()@plt>
    0x2c43e6d: mov    rdi,rbx
    0x2c43e70: pop    rbx
    0x2c43e71: jmp    1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    */
    xp2::unimplemented(0x2c43e60);
}

// XP2 pending 0x2c43fb0
xp2::Type<"AutoVariableString"> Religion::toString() const {
    /* XP2 assembly
    0x2c43fb0: push   rbp
    0x2c43fb1: push   r15
    0x2c43fb3: push   r14
    0x2c43fb5: push   r13
    0x2c43fb7: push   r12
    0x2c43fb9: push   rbx
    0x2c43fba: sub    rsp,0x28
    0x2c43fbe: mov    rbx,rsi
    0x2c43fc1: mov    r14,rdi
    0x2c43fc4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c43fc9: mov    esi,0x200
    0x2c43fce: mov    rdi,r14
    0x2c43fd1: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c43fd6: mov    edx,DWORD PTR [rbx+0x8]
    0x2c43fd9: mov    ecx,DWORD PTR [rbx+0xc]
    0x2c43fdc: mov    r8d,DWORD PTR [rbx+0x10]
    0x2c43fe0: mov    r9d,DWORD PTR [rbx+0x14]
    0x2c43fe4: mov    eax,DWORD PTR [rbx+0x18]
    0x2c43fe7: mov    QWORD PTR [rsp+0x20],rax
    0x2c43fec: mov    eax,DWORD PTR [rbx+0x1c]
    0x2c43fef: mov    QWORD PTR [rsp+0x18],rax
    0x2c43ff4: mov    eax,DWORD PTR [rbx+0x20]
    0x2c43ff7: mov    QWORD PTR [rsp+0x10],rax
    0x2c43ffc: mov    eax,DWORD PTR [rbx+0x24]
    0x2c43fff: mov    QWORD PTR [rsp+0x8],rax
    0x2c44004: mov    eax,DWORD PTR [rbx+0x28]
    0x2c44007: mov    QWORD PTR [rsp],rax
    0x2c4400b: movzx  ebp,BYTE PTR [rbx+0x2c]
    0x2c4400f: movzx  r10d,BYTE PTR [rbx+0x2d]
    0x2c44014: movzx  r11d,BYTE PTR [rbx+0x2e]
    0x2c44019: mov    r15d,DWORD PTR [rbx+0x30]
    0x2c4401d: mov    r12d,DWORD PTR [rbx+0x34]
    0x2c44021: mov    r13d,DWORD PTR [rbx+0x38]
    0x2c44025: mov    ebx,DWORD PTR [rbx+0x3c]
    0x2c44028: lea    rsi,[rip+0x32f171]        # 2f731a0 <Serialization::InitiationYieldPopulation_CurrentVersion+0x4>
    0x2c4402f: mov    eax,0x0
    0x2c44034: mov    rdi,r14
    0x2c44037: push   rbx
    0x2c44038: push   r13
    0x2c4403a: push   r12
    0x2c4403c: push   r15
    0x2c4403e: push   r11
    0x2c44040: push   r10
    0x2c44042: push   rbp
    0x2c44043: push   QWORD PTR [rsp+0x38]
    0x2c44047: push   QWORD PTR [rsp+0x48]
    0x2c4404b: push   QWORD PTR [rsp+0x58]
    0x2c4404f: push   QWORD PTR [rsp+0x68]
    0x2c44053: push   QWORD PTR [rsp+0x78]
    0x2c44057: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c4405c: add    rsp,0x60
    0x2c44060: mov    rax,r14
    0x2c44063: add    rsp,0x28
    0x2c44067: pop    rbx
    0x2c44068: pop    r12
    0x2c4406a: pop    r13
    0x2c4406c: pop    r14
    0x2c4406e: pop    r15
    0x2c44070: pop    rbp
    0x2c44071: ret
    0x2c44072: mov    rbx,rax
    0x2c44075: mov    rdi,r14
    0x2c44078: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c4407d: mov    rdi,rbx
    0x2c44080: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c43fb0);
}

} // namespace xp2::GameCore::Unit
