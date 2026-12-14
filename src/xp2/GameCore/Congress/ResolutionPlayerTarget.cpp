#include "xp2/GameCore/Congress/ResolutionPlayerTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c584f0
String::Basic ResolutionPlayerTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c584f0: push   rbx
    0x2c584f1: sub    rsp,0x20
    0x2c584f5: mov    rbx,rdi
    0x2c584f8: mov    esi,DWORD PTR [rsi+0x8]
    0x2c584fb: lea    rdi,[rsp+0x8]
    0x2c58500: call   1e974c0 <std::__1::to_string(int)@plt>
    0x2c58505: test   BYTE PTR [rsp+0x8],0x1
    0x2c5850a: lea    rsi,[rsp+0x9]
    0x2c5850f: cmovne rsi,QWORD PTR [rsp+0x18]
    0x2c58515: mov    rdi,rbx
    0x2c58518: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5851d: lea    rdi,[rsp+0x8]
    0x2c58522: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2c58527: mov    rax,rbx
    0x2c5852a: add    rsp,0x20
    0x2c5852e: pop    rbx
    0x2c5852f: ret
    0x2c58530: mov    rbx,rax
    0x2c58533: lea    rdi,[rsp+0x8]
    0x2c58538: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2c5853d: mov    rdi,rbx
    0x2c58540: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c584f0);
}

// XP2 pending 0x2c58620
void ResolutionPlayerTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c58620: push   rbp
    0x2c58621: push   r15
    0x2c58623: push   r14
    0x2c58625: push   r12
    0x2c58627: push   rbx
    0x2c58628: sub    rsp,0x10
    0x2c5862c: mov    r14,rdx
    0x2c5862f: mov    ebp,esi
    0x2c58631: mov    rbx,rdi
    0x2c58634: mov    rdi,r14
    0x2c58637: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5863c: add    rbx,0x110
    0x2c58643: movsxd rsi,ebp
    0x2c58646: mov    rdi,rbx
    0x2c58649: call   1e9eda0 <Types::StaticArray<Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5864e: mov    rbp,rax
    0x2c58651: mov    rdi,rbp
    0x2c58654: call   1ebcf70 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c58659: mov    rbx,rax
    0x2c5865c: mov    rdi,rbp
    0x2c5865f: call   1f1a920 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c58664: mov    r15,rax
    0x2c58667: cmp    rbx,r15
    0x2c5866a: je     2c586b6
    0x2c5866c: lea    r12,[rsp+0x8]
    0x2c58671: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c58680: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c58685: mov    esi,DWORD PTR [rbx]
    0x2c58687: mov    rdi,rax
    0x2c5868a: call   1ee6e10 <GameCore::Player::Manager::GetCivilizationName(GameCore::PlayerTypes) const@plt>
    0x2c5868f: mov    rdi,r12
    0x2c58692: mov    rsi,rax
    0x2c58695: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5869a: mov    rdi,r14
    0x2c5869d: mov    rsi,r12
    0x2c586a0: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c586a5: mov    rdi,r12
    0x2c586a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c586ad: add    rbx,0x4
    0x2c586b1: cmp    r15,rbx
    0x2c586b4: jne    2c58680
    0x2c586b6: add    rsp,0x10
    0x2c586ba: pop    rbx
    0x2c586bb: pop    r12
    0x2c586bd: pop    r14
    0x2c586bf: pop    r15
    0x2c586c1: pop    rbp
    0x2c586c2: ret
    0x2c586c3: mov    rbx,rax
    0x2c586c6: lea    rdi,[rsp+0x8]
    0x2c586cb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c586d0: mov    rdi,rbx
    0x2c586d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c58620);
}

// XP2 pending 0x2c586e0
void ResolutionPlayerTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c586e0: push   rbp
    0x2c586e1: push   r15
    0x2c586e3: push   r14
    0x2c586e5: push   r13
    0x2c586e7: push   r12
    0x2c586e9: push   rbx
    0x2c586ea: push   rax
    0x2c586eb: mov    r14,rdx
    0x2c586ee: mov    ebp,esi
    0x2c586f0: mov    rbx,rdi
    0x2c586f3: mov    rdi,r14
    0x2c586f6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c586fb: add    rbx,0x110
    0x2c58702: movsxd rsi,ebp
    0x2c58705: mov    rdi,rbx
    0x2c58708: call   1e9eda0 <Types::StaticArray<Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5870d: mov    rbp,rax
    0x2c58710: mov    rdi,rbp
    0x2c58713: call   1ebcf70 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c58718: mov    rbx,rax
    0x2c5871b: mov    rdi,rbp
    0x2c5871e: call   1f1a920 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c58723: mov    r15,rax
    0x2c58726: cmp    rbx,r15
    0x2c58729: je     2c58773
    0x2c5872b: mov    r12,rsp
    0x2c5872e: lea    r13,[rip+0x2bf309]        # 2f17a3e <typeinfo name for GameCore::City::Commands::Destroy+0x9e>
    0x2c58735: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c58740: mov    rdi,r12
    0x2c58743: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c58748: mov    edx,DWORD PTR [rbx]
    0x2c5874a: xor    eax,eax
    0x2c5874c: mov    rdi,r12
    0x2c5874f: mov    rsi,r13
    0x2c58752: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2c58757: mov    rdi,r14
    0x2c5875a: mov    rsi,r12
    0x2c5875d: call   1f928b0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2c58762: mov    rdi,r12
    0x2c58765: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5876a: add    rbx,0x4
    0x2c5876e: cmp    r15,rbx
    0x2c58771: jne    2c58740
    0x2c58773: add    rsp,0x8
    0x2c58777: pop    rbx
    0x2c58778: pop    r12
    0x2c5877a: pop    r13
    0x2c5877c: pop    r14
    0x2c5877e: pop    r15
    0x2c58780: pop    rbp
    0x2c58781: ret
    0x2c58782: mov    rbx,rax
    0x2c58785: mov    rdi,rsp
    0x2c58788: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5878d: mov    rdi,rbx
    0x2c58790: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c586e0);
}

// XP2 pending 0x2c58910
void ResolutionPlayerTarget::GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c58910: push   r15
    0x2c58912: push   r14
    0x2c58914: push   r13
    0x2c58916: push   r12
    0x2c58918: push   rbx
    0x2c58919: sub    rsp,0x10
    0x2c5891d: mov    r14,rsi
    0x2c58920: mov    r13,rdi
    0x2c58923: add    r13,0xc
    0x2c58927: mov    rdi,r13
    0x2c5892a: call   1e5c520 <Types::StaticArray<GameCore::PlayerTypes, 64ul>::size() const@plt>
    0x2c5892f: test   eax,eax
    0x2c58931: je     2c589da
    0x2c58937: lea    r15,[rsp+0x8]
    0x2c5893c: lea    r12,[rip+0x2bf0fb]        # 2f17a3e <typeinfo name for GameCore::City::Commands::Destroy+0x9e>
    0x2c58943: xor    ebx,ebx
    0x2c58945: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c58950: mov    rdi,r13
    0x2c58953: mov    rsi,rbx
    0x2c58956: call   1e56d30 <Types::StaticArray<GameCore::PlayerTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5895b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5895e: je     2c589b0
    0x2c58960: mov    rdi,r15
    0x2c58963: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c58968: mov    rdi,r13
    0x2c5896b: mov    rsi,rbx
    0x2c5896e: call   1e56d30 <Types::StaticArray<GameCore::PlayerTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c58973: mov    edx,DWORD PTR [rax]
    0x2c58975: xor    eax,eax
    0x2c58977: mov    rdi,r15
    0x2c5897a: mov    rsi,r12
    0x2c5897d: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2c58982: mov    rdi,r14
    0x2c58985: mov    rsi,rbx
    0x2c58988: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5898d: mov    rdi,rax
    0x2c58990: mov    rsi,r15
    0x2c58993: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2c58998: mov    rdi,r15
    0x2c5899b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c589a0: jmp    2c589c3
    0x2c589a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c589b0: mov    rdi,r14
    0x2c589b3: mov    rsi,rbx
    0x2c589b6: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c589bb: mov    rdi,rax
    0x2c589be: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c589c3: add    rbx,0x1
    0x2c589c7: mov    rdi,r13
    0x2c589ca: call   1e5c520 <Types::StaticArray<GameCore::PlayerTypes, 64ul>::size() const@plt>
    0x2c589cf: mov    eax,eax
    0x2c589d1: cmp    rbx,rax
    0x2c589d4: jb     2c58950
    0x2c589da: add    rsp,0x10
    0x2c589de: pop    rbx
    0x2c589df: pop    r12
    0x2c589e1: pop    r13
    0x2c589e3: pop    r14
    0x2c589e5: pop    r15
    0x2c589e7: ret
    0x2c589e8: mov    rbx,rax
    0x2c589eb: lea    rdi,[rsp+0x8]
    0x2c589f0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c589f5: mov    rdi,rbx
    0x2c589f8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c58910);
}

// XP2 pending 0x2c58a60
Serialization::OStream & ResolutionPlayerTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c58a60: push   r14
    0x2c58a62: push   rbx
    0x2c58a63: push   rax
    0x2c58a64: mov    rbx,rsi
    0x2c58a67: mov    r14,rdi
    0x2c58a6a: mov    DWORD PTR [rsp+0x4],0x2
    0x2c58a72: lea    rsi,[rsp+0x4]
    0x2c58a77: mov    rdi,rbx
    0x2c58a7a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c58a7f: lea    rsi,[r14+0x8]
    0x2c58a83: mov    rdi,rbx
    0x2c58a86: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x2c58a8b: lea    rsi,[r14+0x110]
    0x2c58a92: mov    rdi,rbx
    0x2c58a95: call   1f7ca70 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c58a9a: lea    rsi,[r14+0xc]
    0x2c58a9e: mov    rdi,rbx
    0x2c58aa1: call   1e23ec0 <Serialization::OStream& Serialization::operator<< <GameCore::PlayerTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::PlayerTypes, 64ul> const&)@plt>
    0x2c58aa6: mov    rax,rbx
    0x2c58aa9: add    rsp,0x8
    0x2c58aad: pop    rbx
    0x2c58aae: pop    r14
    0x2c58ab0: ret
    */
    xp2::unimplemented(0x2c58a60);
}

// XP2 pending 0x2c58ac0
Serialization::IStream & ResolutionPlayerTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c58ac0: push   r14
    0x2c58ac2: push   rbx
    0x2c58ac3: push   rax
    0x2c58ac4: mov    r14,rsi
    0x2c58ac7: mov    rbx,rdi
    0x2c58aca: lea    rsi,[rsp+0x4]
    0x2c58acf: mov    rdi,r14
    0x2c58ad2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c58ad7: lea    rsi,[rbx+0x8]
    0x2c58adb: mov    rdi,r14
    0x2c58ade: call   1faa940 <Serialization::operator>>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x2c58ae3: lea    rsi,[rbx+0x110]
    0x2c58aea: mov    rdi,r14
    0x2c58aed: call   1ef37b0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c58af2: add    rbx,0xc
    0x2c58af6: mov    edx,DWORD PTR [rsp+0x4]
    0x2c58afa: mov    DWORD PTR [rsp],0x2
    0x2c58b01: mov    rcx,rsp
    0x2c58b04: mov    rdi,r14
    0x2c58b07: mov    rsi,rbx
    0x2c58b0a: mov    r8,rbx
    0x2c58b0d: call   1f8dcf0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::PlayerTypes, 64ul>, Types::StaticArray<GameCore::PlayerTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::PlayerTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::PlayerTypes, 64ul>&)@plt>
    0x2c58b12: mov    rax,r14
    0x2c58b15: add    rsp,0x8
    0x2c58b19: pop    rbx
    0x2c58b1a: pop    r14
    0x2c58b1c: ret
    */
    xp2::unimplemented(0x2c58ac0);
}

// XP2 pending 0x2c5f2f0
ResolutionPlayerTarget::ResolutionPlayerTarget() {
    /* XP2 assembly
    0x2c5f2f0: push   rbx
    0x2c5f2f1: mov    rbx,rdi
    0x2c5f2f4: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f2f9: mov    rax,QWORD PTR [rip+0xeb3c20]        # 3b12f20 <vtable for GameCore::Congress::ResolutionPlayerTarget+0x2b2a0>
    0x2c5f300: add    rax,0x10
    0x2c5f304: mov    QWORD PTR [rbx],rax
    0x2c5f307: add    rbx,0x110
    0x2c5f30e: mov    rdi,rbx
    0x2c5f311: pop    rbx
    0x2c5f312: jmp    1f0b300 <Types::StaticArray<Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    xp2::unimplemented(0x2c5f2f0);
}

// XP2 pending 0x2c62a60
ResolutionPlayerTarget::~ResolutionPlayerTarget() {
    /* XP2 assembly
    0x2c62a60: mov    rax,QWORD PTR [rip+0xeb04b9]        # 3b12f20 <vtable for GameCore::Congress::ResolutionPlayerTarget+0x2b2a0>
    0x2c62a67: add    rax,0x10
    0x2c62a6b: mov    QWORD PTR [rdi],rax
    0x2c62a6e: add    rdi,0x110
    0x2c62a75: jmp    1ed4340 <Types::StaticArray<Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x2c62a60);
}

} // namespace xp2::GameCore::Congress
