#include "xp2/GameCore/AI/BehaviorTree/DataEntry.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26c3700
void DataEntry::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26c3700: push   r15
    0x26c3702: push   r14
    0x26c3704: push   rbx
    0x26c3705: sub    rsp,0x10
    0x26c3709: mov    r14,rsi
    0x26c370c: mov    r15,rdi
    0x26c370f: mov    DWORD PTR [rsp+0xc],0x1
    0x26c3717: lea    rsi,[rsp+0xc]
    0x26c371c: mov    rdi,r14
    0x26c371f: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26c3724: mov    rdi,r14
    0x26c3727: mov    rsi,r15
    0x26c372a: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26c372f: mov    DWORD PTR [rsp+0x8],0xc
    0x26c3737: lea    rsi,[rsp+0x8]
    0x26c373c: mov    rdi,r14
    0x26c373f: call   1e3bfd0 <Serialization::OStream& Serialization::OStream::operator<< <GameCore::AI::BehaviorTree::DataTypes>(GameCore::AI::BehaviorTree::DataTypes const&)@plt>
    0x26c3744: add    r15,0x4
    0x26c3748: mov    ebx,0xc
    0x26c374d: nop    DWORD PTR [rax]
    0x26c3750: mov    rdi,r14
    0x26c3753: mov    rsi,r15
    0x26c3756: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26c375b: add    r15,0x4
    0x26c375f: add    rbx,0xffffffffffffffff
    0x26c3763: jne    26c3750
    0x26c3765: add    rsp,0x10
    0x26c3769: pop    rbx
    0x26c376a: pop    r14
    0x26c376c: pop    r15
    0x26c376e: ret
    */
    xp2::unimplemented(0x26c3700);
}

// XP2 pending 0x26c3790
void DataEntry::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26c3790: push   r15
    0x26c3792: push   r14
    0x26c3794: push   r12
    0x26c3796: push   rbx
    0x26c3797: sub    rsp,0x18
    0x26c379b: mov    r14,rsi
    0x26c379e: mov    r12,rdi
    0x26c37a1: lea    rsi,[rsp+0x14]
    0x26c37a6: mov    rdi,r14
    0x26c37a9: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26c37ae: mov    rdi,r14
    0x26c37b1: mov    rsi,r12
    0x26c37b4: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26c37b9: lea    rsi,[rsp+0xc]
    0x26c37be: mov    rdi,r14
    0x26c37c1: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26c37c6: cmp    DWORD PTR [rsp+0xc],0x0
    0x26c37cb: jle    26c380a
    0x26c37cd: add    r12,0x4
    0x26c37d1: xor    ebx,ebx
    0x26c37d3: lea    r15,[rsp+0x10]
    0x26c37d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x26c37e0: mov    rdi,r14
    0x26c37e3: cmp    rbx,0xb
    0x26c37e7: ja     26c37f0
    0x26c37e9: mov    rsi,r12
    0x26c37ec: jmp    26c37f3
    0x26c37ee: xchg   ax,ax
    0x26c37f0: mov    rsi,r15
    0x26c37f3: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26c37f8: add    rbx,0x1
    0x26c37fc: movsxd rax,DWORD PTR [rsp+0xc]
    0x26c3801: add    r12,0x4
    0x26c3805: cmp    rbx,rax
    0x26c3808: jl     26c37e0
    0x26c380a: add    rsp,0x18
    0x26c380e: pop    rbx
    0x26c380f: pop    r12
    0x26c3811: pop    r14
    0x26c3813: pop    r15
    0x26c3815: ret
    */
    xp2::unimplemented(0x26c3790);
}

// XP2 pending 0x26c4b00
DataEntry::DataEntry(unsigned int stringHash) {
    /* XP2 assembly
    0x26c4b00: mov    DWORD PTR [rdi],esi
    0x26c4b02: pcmpeqd xmm0,xmm0
    0x26c4b06: movdqu XMMWORD PTR [rdi+0x24],xmm0
    0x26c4b0b: movdqu XMMWORD PTR [rdi+0x14],xmm0
    0x26c4b10: movdqu XMMWORD PTR [rdi+0x4],xmm0
    0x26c4b15: ret
    */
    xp2::unimplemented(0x26c4b00);
}

// XP2 pending 0x26c6bd0
DataEntry::DataEntry() {
    /* XP2 assembly
    0x26c6bd0: pcmpeqd xmm0,xmm0
    0x26c6bd4: movdqu XMMWORD PTR [rdi+0x20],xmm0
    0x26c6bd9: movdqu XMMWORD PTR [rdi+0x10],xmm0
    0x26c6bde: movdqu XMMWORD PTR [rdi],xmm0
    0x26c6be2: mov    DWORD PTR [rdi+0x30],0xffffffff
    0x26c6be9: ret
    */
    xp2::unimplemented(0x26c6bd0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
