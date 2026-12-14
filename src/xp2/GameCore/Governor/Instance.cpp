#include "xp2/GameCore/Governor/Instance.hpp"

namespace xp2::GameCore::Governor {

// XP2 pending 0x2a37710
xp2::Type<"AutoVariableString"> Instance::toString() const {
    /* XP2 assembly
    0x2a37710: push   rbp
    0x2a37711: push   r15
    0x2a37713: push   r14
    0x2a37715: push   r13
    0x2a37717: push   r12
    0x2a37719: push   rbx
    0x2a3771a: sub    rsp,0x78
    0x2a3771e: mov    rbx,rsi
    0x2a37721: mov    r14,rdi
    0x2a37724: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a37729: mov    esi,0x40
    0x2a3772e: mov    rdi,r14
    0x2a37731: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a37736: mov    eax,DWORD PTR [rbx+0x4]
    0x2a37739: mov    DWORD PTR [rsp+0x4],eax
    0x2a3773d: mov    eax,DWORD PTR [rbx+0x1c]
    0x2a37740: mov    DWORD PTR [rsp],eax
    0x2a37743: lea    rdi,[rbx+0x8]
    0x2a37747: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a3774c: mov    QWORD PTR [rsp+0x10],rax
    0x2a37751: lea    rdi,[rbx+0x10]
    0x2a37755: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2a3775a: mov    ebp,eax
    0x2a3775c: mov    eax,DWORD PTR [rbx+0x18]
    0x2a3775f: mov    QWORD PTR [rsp+0x70],rax
    0x2a37764: mov    eax,DWORD PTR [rbx+0x1c]
    0x2a37767: mov    QWORD PTR [rsp+0x68],rax
    0x2a3776c: mov    eax,DWORD PTR [rbx+0x20]
    0x2a3776f: mov    QWORD PTR [rsp+0x60],rax
    0x2a37774: mov    eax,DWORD PTR [rbx+0x24]
    0x2a37777: mov    QWORD PTR [rsp+0x58],rax
    0x2a3777c: mov    eax,DWORD PTR [rbx+0x28]
    0x2a3777f: mov    QWORD PTR [rsp+0x50],rax
    0x2a37784: mov    eax,DWORD PTR [rbx+0x2c]
    0x2a37787: mov    QWORD PTR [rsp+0x48],rax
    0x2a3778c: mov    eax,DWORD PTR [rbx+0x30]
    0x2a3778f: mov    QWORD PTR [rsp+0x40],rax
    0x2a37794: movzx  eax,BYTE PTR [rbx+0x34]
    0x2a37798: mov    QWORD PTR [rsp+0x38],rax
    0x2a3779d: mov    eax,DWORD PTR [rbx+0x88]
    0x2a377a3: mov    QWORD PTR [rsp+0x30],rax
    0x2a377a8: mov    eax,DWORD PTR [rbx+0x8c]
    0x2a377ae: mov    QWORD PTR [rsp+0x28],rax
    0x2a377b3: mov    eax,DWORD PTR [rbx+0x90]
    0x2a377b9: mov    QWORD PTR [rsp+0x20],rax
    0x2a377be: mov    eax,DWORD PTR [rbx+0x94]
    0x2a377c4: mov    QWORD PTR [rsp+0x18],rax
    0x2a377c9: mov    eax,DWORD PTR [rbx+0xc0]
    0x2a377cf: mov    QWORD PTR [rsp+0x8],rax
    0x2a377d4: mov    r15d,DWORD PTR [rbx+0xc4]
    0x2a377db: mov    r12d,DWORD PTR [rbx+0xc8]
    0x2a377e2: mov    r11d,DWORD PTR [rbx+0xcc]
    0x2a377e9: mov    r13d,DWORD PTR [rbx+0xd0]
    0x2a377f0: mov    r10d,DWORD PTR [rbx+0xd4]
    0x2a377f7: movzx  ebx,BYTE PTR [rbx+0x98]
    0x2a377fe: sub    rsp,0x8
    0x2a37802: lea    rsi,[rip+0x51da4c]        # 2f55255 <Serialization::CurrentGrievenceScoreModifierListVersion+0x85>
    0x2a37809: mov    eax,0x0
    0x2a3780e: mov    rdi,r14
    0x2a37811: mov    edx,DWORD PTR [rsp+0x8]
    0x2a37815: mov    ecx,DWORD PTR [rsp+0xc]
    0x2a37819: mov    r8,QWORD PTR [rsp+0x18]
    0x2a3781e: mov    r9d,ebp
    0x2a37821: push   rbx
    0x2a37822: push   r10
    0x2a37824: push   r13
    0x2a37826: push   r11
    0x2a37828: push   r12
    0x2a3782a: push   r15
    0x2a3782c: push   QWORD PTR [rsp+0x40]
    0x2a37830: push   QWORD PTR [rsp+0x58]
    0x2a37834: push   QWORD PTR [rsp+0x68]
    0x2a37838: push   QWORD PTR [rsp+0x78]
    0x2a3783c: push   QWORD PTR [rsp+0x88]
    0x2a37843: push   QWORD PTR [rsp+0x98]
    0x2a3784a: push   QWORD PTR [rsp+0xa8]
    0x2a37851: push   QWORD PTR [rsp+0xb8]
    0x2a37858: push   QWORD PTR [rsp+0xc8]
    0x2a3785f: push   QWORD PTR [rsp+0xd8]
    0x2a37866: push   QWORD PTR [rsp+0xe8]
    0x2a3786d: push   QWORD PTR [rsp+0xf8]
    0x2a37874: push   QWORD PTR [rsp+0x108]
    0x2a3787b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a37880: add    rsp,0xa0
    0x2a37887: mov    rax,r14
    0x2a3788a: add    rsp,0x78
    0x2a3788e: pop    rbx
    0x2a3788f: pop    r12
    0x2a37891: pop    r13
    0x2a37893: pop    r14
    0x2a37895: pop    r15
    0x2a37897: pop    rbp
    0x2a37898: ret
    0x2a37899: mov    rbx,rax
    0x2a3789c: mov    rdi,r14
    0x2a3789f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a378a4: mov    rdi,rbx
    0x2a378a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a37710);
}

} // namespace xp2::GameCore::Governor
