#include "xp2/GameCore/City/GeneratedPowerSource.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x28c0660
xp2::Type<"AutoVariableString"> GeneratedPowerSource::toString() const {
    /* XP2 assembly
    0x28c0660: push   rbp
    0x28c0661: push   r15
    0x28c0663: push   r14
    0x28c0665: push   r12
    0x28c0667: push   rbx
    0x28c0668: sub    rsp,0x20
    0x28c066c: mov    rbx,rsi
    0x28c066f: mov    r14,rdi
    0x28c0672: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28c0677: mov    esi,0x100
    0x28c067c: mov    rdi,r14
    0x28c067f: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28c0684: mov    rdi,rbx
    0x28c0687: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28c068c: cvtss2sd xmm0,xmm0
    0x28c0690: movsd  QWORD PTR [rsp+0x18],xmm0
    0x28c0696: mov    r15d,DWORD PTR [rbx+0x4]
    0x28c069a: lea    rdi,[rbx+0x8]
    0x28c069e: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28c06a3: cvtss2sd xmm0,xmm0
    0x28c06a7: movsd  QWORD PTR [rsp+0x10],xmm0
    0x28c06ad: lea    rbp,[rbx+0x10]
    0x28c06b1: mov    rdi,rbp
    0x28c06b4: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x28c06b9: mov    r12d,eax
    0x28c06bc: mov    rdi,rbp
    0x28c06bf: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x28c06c4: mov    ebp,eax
    0x28c06c6: mov    r9d,DWORD PTR [rbx+0x18]
    0x28c06ca: mov    eax,DWORD PTR [rbx+0x1c]
    0x28c06cd: mov    DWORD PTR [rsp],eax
    0x28c06d0: lea    rsi,[rip+0x664247]        # 2f2491e <Serialization::CurrentVersion+0x236>
    0x28c06d7: mov    al,0x2
    0x28c06d9: mov    rdi,r14
    0x28c06dc: movsd  xmm0,QWORD PTR [rsp+0x18]
    0x28c06e2: mov    edx,r15d
    0x28c06e5: movsd  xmm1,QWORD PTR [rsp+0x10]
    0x28c06eb: mov    ecx,r12d
    0x28c06ee: mov    r8d,ebp
    0x28c06f1: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28c06f6: mov    rax,r14
    0x28c06f9: add    rsp,0x20
    0x28c06fd: pop    rbx
    0x28c06fe: pop    r12
    0x28c0700: pop    r14
    0x28c0702: pop    r15
    0x28c0704: pop    rbp
    0x28c0705: ret
    0x28c0706: mov    rbx,rax
    0x28c0709: mov    rdi,r14
    0x28c070c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28c0711: mov    rdi,rbx
    0x28c0714: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28c0660);
}

} // namespace xp2::GameCore::City
