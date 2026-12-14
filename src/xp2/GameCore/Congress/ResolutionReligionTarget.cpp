#include "xp2/GameCore/Congress/ResolutionReligionTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c58b80
String::Basic ResolutionReligionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c58b80: push   r14
    0x2c58b82: push   rbx
    0x2c58b83: push   rax
    0x2c58b84: mov    rbx,rsi
    0x2c58b87: mov    r14,rdi
    0x2c58b8a: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2c58b8f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c58b92: mov    rdi,rax
    0x2c58b95: call   1ecdcb0 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes) const@plt>
    0x2c58b9a: mov    rdi,r14
    0x2c58b9d: test   rax,rax
    0x2c58ba0: je     2c58bac
    0x2c58ba2: mov    rsi,rax
    0x2c58ba5: call   1f4d730 <GameCore::Game::ReligionData::GetName() const@plt>
    0x2c58baa: jmp    2c58bb1
    0x2c58bac: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c58bb1: mov    rax,r14
    0x2c58bb4: add    rsp,0x8
    0x2c58bb8: pop    rbx
    0x2c58bb9: pop    r14
    0x2c58bbb: ret
    */
    xp2::unimplemented(0x2c58b80);
}

// XP2 pending 0x2c58ca0
void ResolutionReligionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c58ca0: push   rbp
    0x2c58ca1: push   r15
    0x2c58ca3: push   r14
    0x2c58ca5: push   r13
    0x2c58ca7: push   r12
    0x2c58ca9: push   rbx
    0x2c58caa: push   rax
    0x2c58cab: mov    r14,rdx
    0x2c58cae: mov    ebp,esi
    0x2c58cb0: mov    rbx,rdi
    0x2c58cb3: mov    rdi,r14
    0x2c58cb6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c58cbb: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2c58cc0: mov    r15,rax
    0x2c58cc3: add    rbx,0x110
    0x2c58cca: movsxd rsi,ebp
    0x2c58ccd: mov    rdi,rbx
    0x2c58cd0: call   1ee6db0 <Types::StaticArray<Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c58cd5: mov    rbp,rax
    0x2c58cd8: mov    rdi,rbp
    0x2c58cdb: call   1f66bc0 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c58ce0: mov    rbx,rax
    0x2c58ce3: mov    rdi,rbp
    0x2c58ce6: call   1ed5bd0 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c58ceb: mov    r12,rax
    0x2c58cee: cmp    rbx,r12
    0x2c58cf1: je     2c58d36
    0x2c58cf3: mov    r13,rsp
    0x2c58cf6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c58d00: mov    esi,DWORD PTR [rbx]
    0x2c58d02: mov    rdi,r15
    0x2c58d05: call   1ecdcb0 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes) const@plt>
    0x2c58d0a: test   rax,rax
    0x2c58d0d: je     2c58d2d
    0x2c58d0f: mov    rdi,r13
    0x2c58d12: mov    rsi,rax
    0x2c58d15: call   1f4d730 <GameCore::Game::ReligionData::GetName() const@plt>
    0x2c58d1a: mov    rdi,r14
    0x2c58d1d: mov    rsi,r13
    0x2c58d20: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c58d25: mov    rdi,r13
    0x2c58d28: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c58d2d: add    rbx,0x4
    0x2c58d31: cmp    r12,rbx
    0x2c58d34: jne    2c58d00
    0x2c58d36: add    rsp,0x8
    0x2c58d3a: pop    rbx
    0x2c58d3b: pop    r12
    0x2c58d3d: pop    r13
    0x2c58d3f: pop    r14
    0x2c58d41: pop    r15
    0x2c58d43: pop    rbp
    0x2c58d44: ret
    0x2c58d45: mov    rbx,rax
    0x2c58d48: mov    rdi,rsp
    0x2c58d4b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c58d50: mov    rdi,rbx
    0x2c58d53: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c58ca0);
}

// XP2 pending 0x2c58d60
void ResolutionReligionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c58d60: push   rbp
    0x2c58d61: push   r15
    0x2c58d63: push   r14
    0x2c58d65: push   r13
    0x2c58d67: push   r12
    0x2c58d69: push   rbx
    0x2c58d6a: push   rax
    0x2c58d6b: mov    r14,rdx
    0x2c58d6e: mov    ebp,esi
    0x2c58d70: mov    rbx,rdi
    0x2c58d73: mov    rdi,r14
    0x2c58d76: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c58d7b: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2c58d80: mov    r15,rax
    0x2c58d83: add    rbx,0x110
    0x2c58d8a: movsxd rsi,ebp
    0x2c58d8d: mov    rdi,rbx
    0x2c58d90: call   1ee6db0 <Types::StaticArray<Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c58d95: mov    rbp,rax
    0x2c58d98: mov    rdi,rbp
    0x2c58d9b: call   1f66bc0 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c58da0: mov    rbx,rax
    0x2c58da3: mov    rdi,rbp
    0x2c58da6: call   1ed5bd0 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c58dab: mov    r12,rax
    0x2c58dae: cmp    rbx,r12
    0x2c58db1: je     2c58df6
    0x2c58db3: mov    r13,rsp
    0x2c58db6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c58dc0: mov    esi,DWORD PTR [rbx]
    0x2c58dc2: mov    rdi,r15
    0x2c58dc5: call   1ecdcb0 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes) const@plt>
    0x2c58dca: test   rax,rax
    0x2c58dcd: je     2c58ded
    0x2c58dcf: mov    rdi,r13
    0x2c58dd2: mov    rsi,rax
    0x2c58dd5: call   1f4d730 <GameCore::Game::ReligionData::GetName() const@plt>
    0x2c58dda: mov    rdi,r14
    0x2c58ddd: mov    rsi,r13
    0x2c58de0: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c58de5: mov    rdi,r13
    0x2c58de8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c58ded: add    rbx,0x4
    0x2c58df1: cmp    r12,rbx
    0x2c58df4: jne    2c58dc0
    0x2c58df6: add    rsp,0x8
    0x2c58dfa: pop    rbx
    0x2c58dfb: pop    r12
    0x2c58dfd: pop    r13
    0x2c58dff: pop    r14
    0x2c58e01: pop    r15
    0x2c58e03: pop    rbp
    0x2c58e04: ret
    0x2c58e05: mov    rbx,rax
    0x2c58e08: mov    rdi,rsp
    0x2c58e0b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c58e10: mov    rdi,rbx
    0x2c58e13: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c58d60);
}

// XP2 pending 0x2c58fd0
void ResolutionReligionTarget::GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c58fd0: push   rbp
    0x2c58fd1: push   r15
    0x2c58fd3: push   r14
    0x2c58fd5: push   r13
    0x2c58fd7: push   r12
    0x2c58fd9: push   rbx
    0x2c58fda: push   rax
    0x2c58fdb: mov    r14,rsi
    0x2c58fde: mov    r12,rdi
    0x2c58fe1: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2c58fe6: mov    r15,rax
    0x2c58fe9: add    r12,0xc
    0x2c58fed: mov    rdi,r12
    0x2c58ff0: call   1f97750 <Types::StaticArray<GameCore::ReligionTypes, 64ul>::size() const@plt>
    0x2c58ff5: test   eax,eax
    0x2c58ff7: je     2c5909a
    0x2c58ffd: xor    ebx,ebx
    0x2c58fff: mov    r13,rsp
    0x2c59002: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c59010: mov    rdi,r12
    0x2c59013: mov    rsi,rbx
    0x2c59016: call   1e5c550 <Types::StaticArray<GameCore::ReligionTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5901b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5901e: je     2c59070
    0x2c59020: mov    rdi,r12
    0x2c59023: mov    rsi,rbx
    0x2c59026: call   1e5c550 <Types::StaticArray<GameCore::ReligionTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5902b: mov    esi,DWORD PTR [rax]
    0x2c5902d: mov    rdi,r15
    0x2c59030: call   1ecdcb0 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes) const@plt>
    0x2c59035: test   rax,rax
    0x2c59038: je     2c59070
    0x2c5903a: mov    rdi,r13
    0x2c5903d: mov    rsi,rax
    0x2c59040: call   1f4d730 <GameCore::Game::ReligionData::GetName() const@plt>
    0x2c59045: mov    rdi,r13
    0x2c59048: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c5904d: mov    rbp,rax
    0x2c59050: mov    rdi,r14
    0x2c59053: mov    rsi,rbx
    0x2c59056: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5905b: mov    rdi,rax
    0x2c5905e: mov    rsi,rbp
    0x2c59061: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c59066: mov    rdi,r13
    0x2c59069: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5906e: jmp    2c59083
    0x2c59070: mov    rdi,r14
    0x2c59073: mov    rsi,rbx
    0x2c59076: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5907b: mov    rdi,rax
    0x2c5907e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c59083: add    rbx,0x1
    0x2c59087: mov    rdi,r12
    0x2c5908a: call   1f97750 <Types::StaticArray<GameCore::ReligionTypes, 64ul>::size() const@plt>
    0x2c5908f: mov    eax,eax
    0x2c59091: cmp    rbx,rax
    0x2c59094: jb     2c59010
    0x2c5909a: add    rsp,0x8
    0x2c5909e: pop    rbx
    0x2c5909f: pop    r12
    0x2c590a1: pop    r13
    0x2c590a3: pop    r14
    0x2c590a5: pop    r15
    0x2c590a7: pop    rbp
    0x2c590a8: ret
    0x2c590a9: mov    rbx,rax
    0x2c590ac: mov    rdi,rsp
    0x2c590af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c590b4: mov    rdi,rbx
    0x2c590b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c58fd0);
}

// XP2 pending 0x2c59130
Serialization::OStream & ResolutionReligionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c59130: push   r14
    0x2c59132: push   rbx
    0x2c59133: push   rax
    0x2c59134: mov    rbx,rsi
    0x2c59137: mov    r14,rdi
    0x2c5913a: mov    DWORD PTR [rsp+0x4],0x2
    0x2c59142: lea    rsi,[rsp+0x4]
    0x2c59147: mov    rdi,rbx
    0x2c5914a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5914f: lea    rsi,[r14+0x8]
    0x2c59153: mov    rdi,rbx
    0x2c59156: call   1eabb60 <Serialization::operator<<(Serialization::OStream&, GameCore::ReligionTypes const&)@plt>
    0x2c5915b: lea    rsi,[r14+0x110]
    0x2c59162: mov    rdi,rbx
    0x2c59165: call   1e04430 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5916a: lea    rsi,[r14+0xc]
    0x2c5916e: mov    rdi,rbx
    0x2c59171: call   1f0baf0 <Serialization::OStream& Serialization::operator<< <GameCore::ReligionTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::ReligionTypes, 64ul> const&)@plt>
    0x2c59176: mov    rax,rbx
    0x2c59179: add    rsp,0x8
    0x2c5917d: pop    rbx
    0x2c5917e: pop    r14
    0x2c59180: ret
    */
    xp2::unimplemented(0x2c59130);
}

// XP2 pending 0x2c59190
Serialization::IStream & ResolutionReligionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c59190: push   r14
    0x2c59192: push   rbx
    0x2c59193: push   rax
    0x2c59194: mov    r14,rsi
    0x2c59197: mov    rbx,rdi
    0x2c5919a: lea    rsi,[rsp+0x4]
    0x2c5919f: mov    rdi,r14
    0x2c591a2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c591a7: lea    rsi,[rbx+0x8]
    0x2c591ab: mov    rdi,r14
    0x2c591ae: call   1eabd10 <Serialization::operator>>(Serialization::IStream&, GameCore::ReligionTypes&)@plt>
    0x2c591b3: lea    rsi,[rbx+0x110]
    0x2c591ba: mov    rdi,r14
    0x2c591bd: call   1f1c6f0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c591c2: add    rbx,0xc
    0x2c591c6: mov    edx,DWORD PTR [rsp+0x4]
    0x2c591ca: mov    DWORD PTR [rsp],0x2
    0x2c591d1: mov    rcx,rsp
    0x2c591d4: mov    rdi,r14
    0x2c591d7: mov    rsi,rbx
    0x2c591da: mov    r8,rbx
    0x2c591dd: call   1e25310 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::ReligionTypes, 64ul>, Types::StaticArray<GameCore::ReligionTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::ReligionTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::ReligionTypes, 64ul>&)@plt>
    0x2c591e2: mov    rax,r14
    0x2c591e5: add    rsp,0x8
    0x2c591e9: pop    rbx
    0x2c591ea: pop    r14
    0x2c591ec: ret
    */
    xp2::unimplemented(0x2c59190);
}

// XP2 pending 0x2c5f320
ResolutionReligionTarget::ResolutionReligionTarget() {
    /* XP2 assembly
    0x2c5f320: push   rbx
    0x2c5f321: mov    rbx,rdi
    0x2c5f324: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f329: mov    rax,QWORD PTR [rip+0xea9560]        # 3b08890 <vtable for GameCore::Congress::ResolutionReligionTarget+0x20a68>
    0x2c5f330: add    rax,0x10
    0x2c5f334: mov    QWORD PTR [rbx],rax
    0x2c5f337: add    rbx,0x110
    0x2c5f33e: mov    rdi,rbx
    0x2c5f341: pop    rbx
    0x2c5f342: jmp    1ead770 <Types::StaticArray<Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    xp2::unimplemented(0x2c5f320);
}

// XP2 pending 0x2c62ba0
ResolutionReligionTarget::~ResolutionReligionTarget() {
    /* XP2 assembly
    0x2c62ba0: mov    rax,QWORD PTR [rip+0xea5ce9]        # 3b08890 <vtable for GameCore::Congress::ResolutionReligionTarget+0x20a68>
    0x2c62ba7: add    rax,0x10
    0x2c62bab: mov    QWORD PTR [rdi],rax
    0x2c62bae: add    rdi,0x110
    0x2c62bb5: jmp    1f0be50 <Types::StaticArray<Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x2c62ba0);
}

} // namespace xp2::GameCore::Congress
