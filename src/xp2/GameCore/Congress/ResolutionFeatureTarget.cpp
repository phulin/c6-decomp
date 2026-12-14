#include "xp2/GameCore/Congress/ResolutionFeatureTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c5e570
String::Basic ResolutionFeatureTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5e570: push   r14
    0x2c5e572: push   rbx
    0x2c5e573: push   rax
    0x2c5e574: mov    rbx,rsi
    0x2c5e577: mov    r14,rdi
    0x2c5e57a: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c5e57f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5e582: mov    rdi,rax
    0x2c5e585: call   1e6f930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::Find(unsigned int) const@plt>
    0x2c5e58a: test   rax,rax
    0x2c5e58d: je     2c5e5a4
    0x2c5e58f: mov    rdi,rax
    0x2c5e592: call   1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x2c5e597: mov    rdi,r14
    0x2c5e59a: mov    rsi,rax
    0x2c5e59d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5e5a2: jmp    2c5e5ac
    0x2c5e5a4: mov    rdi,r14
    0x2c5e5a7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5e5ac: mov    rax,r14
    0x2c5e5af: add    rsp,0x8
    0x2c5e5b3: pop    rbx
    0x2c5e5b4: pop    r14
    0x2c5e5b6: ret
    */
    xp2::unimplemented(0x2c5e570);
}

// XP2 pending 0x2c5e6d0
void ResolutionFeatureTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5e6d0: push   rbp
    0x2c5e6d1: push   r15
    0x2c5e6d3: push   r14
    0x2c5e6d5: push   r13
    0x2c5e6d7: push   r12
    0x2c5e6d9: push   rbx
    0x2c5e6da: push   rax
    0x2c5e6db: mov    r14,rdx
    0x2c5e6de: mov    ebp,esi
    0x2c5e6e0: mov    rbx,rdi
    0x2c5e6e3: mov    rdi,r14
    0x2c5e6e6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5e6eb: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c5e6f0: mov    r15,rax
    0x2c5e6f3: add    rbx,0x110
    0x2c5e6fa: movsxd rsi,ebp
    0x2c5e6fd: mov    rdi,rbx
    0x2c5e700: call   1e53e20 <Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5e705: mov    rbp,rax
    0x2c5e708: mov    rdi,rbp
    0x2c5e70b: call   1f75e50 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5e710: mov    rbx,rax
    0x2c5e713: mov    rdi,rbp
    0x2c5e716: call   1e02bb0 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5e71b: mov    r12,rax
    0x2c5e71e: cmp    rbx,r12
    0x2c5e721: je     2c5e76e
    0x2c5e723: mov    r13,rsp
    0x2c5e726: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5e730: mov    esi,DWORD PTR [rbx]
    0x2c5e732: mov    rdi,r15
    0x2c5e735: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x2c5e73a: test   rax,rax
    0x2c5e73d: je     2c5e765
    0x2c5e73f: mov    rdi,rax
    0x2c5e742: call   1e34400 <GameCore::Definition::Feature::GetFeatureType() const@plt>
    0x2c5e747: mov    rdi,r13
    0x2c5e74a: mov    rsi,rax
    0x2c5e74d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5e752: mov    rdi,r14
    0x2c5e755: mov    rsi,r13
    0x2c5e758: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5e75d: mov    rdi,r13
    0x2c5e760: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5e765: add    rbx,0x4
    0x2c5e769: cmp    r12,rbx
    0x2c5e76c: jne    2c5e730
    0x2c5e76e: add    rsp,0x8
    0x2c5e772: pop    rbx
    0x2c5e773: pop    r12
    0x2c5e775: pop    r13
    0x2c5e777: pop    r14
    0x2c5e779: pop    r15
    0x2c5e77b: pop    rbp
    0x2c5e77c: ret
    0x2c5e77d: mov    rbx,rax
    0x2c5e780: mov    rdi,rsp
    0x2c5e783: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5e788: mov    rdi,rbx
    0x2c5e78b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5e6d0);
}

// XP2 pending 0x2c5e790
void ResolutionFeatureTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5e790: push   rbp
    0x2c5e791: push   r15
    0x2c5e793: push   r14
    0x2c5e795: push   r13
    0x2c5e797: push   r12
    0x2c5e799: push   rbx
    0x2c5e79a: push   rax
    0x2c5e79b: mov    r14,rdx
    0x2c5e79e: mov    ebp,esi
    0x2c5e7a0: mov    rbx,rdi
    0x2c5e7a3: mov    rdi,r14
    0x2c5e7a6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5e7ab: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c5e7b0: mov    r15,rax
    0x2c5e7b3: add    rbx,0x110
    0x2c5e7ba: movsxd rsi,ebp
    0x2c5e7bd: mov    rdi,rbx
    0x2c5e7c0: call   1e53e20 <Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5e7c5: mov    rbp,rax
    0x2c5e7c8: mov    rdi,rbp
    0x2c5e7cb: call   1f75e50 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5e7d0: mov    rbx,rax
    0x2c5e7d3: mov    rdi,rbp
    0x2c5e7d6: call   1e02bb0 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5e7db: mov    r12,rax
    0x2c5e7de: cmp    rbx,r12
    0x2c5e7e1: je     2c5e82e
    0x2c5e7e3: mov    r13,rsp
    0x2c5e7e6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5e7f0: mov    esi,DWORD PTR [rbx]
    0x2c5e7f2: mov    rdi,r15
    0x2c5e7f5: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x2c5e7fa: test   rax,rax
    0x2c5e7fd: je     2c5e825
    0x2c5e7ff: mov    rdi,rax
    0x2c5e802: call   1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x2c5e807: mov    rdi,r13
    0x2c5e80a: mov    rsi,rax
    0x2c5e80d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5e812: mov    rdi,r14
    0x2c5e815: mov    rsi,r13
    0x2c5e818: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5e81d: mov    rdi,r13
    0x2c5e820: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5e825: add    rbx,0x4
    0x2c5e829: cmp    r12,rbx
    0x2c5e82c: jne    2c5e7f0
    0x2c5e82e: add    rsp,0x8
    0x2c5e832: pop    rbx
    0x2c5e833: pop    r12
    0x2c5e835: pop    r13
    0x2c5e837: pop    r14
    0x2c5e839: pop    r15
    0x2c5e83b: pop    rbp
    0x2c5e83c: ret
    0x2c5e83d: mov    rbx,rax
    0x2c5e840: mov    rdi,rsp
    0x2c5e843: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5e848: mov    rdi,rbx
    0x2c5e84b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5e790);
}

// XP2 pending 0x2c5ea00
void ResolutionFeatureTarget::GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c5ea00: push   r15
    0x2c5ea02: push   r14
    0x2c5ea04: push   r13
    0x2c5ea06: push   r12
    0x2c5ea08: push   rbx
    0x2c5ea09: mov    r14,rsi
    0x2c5ea0c: mov    r12,rdi
    0x2c5ea0f: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c5ea14: mov    r15,rax
    0x2c5ea17: add    r12,0xc
    0x2c5ea1b: mov    rdi,r12
    0x2c5ea1e: call   1eb9c10 <Types::StaticArray<GameCore::FeatureTypes, 64ul>::size() const@plt>
    0x2c5ea23: test   eax,eax
    0x2c5ea25: je     2c5eaa6
    0x2c5ea27: xor    ebx,ebx
    0x2c5ea29: nop    DWORD PTR [rax+0x0]
    0x2c5ea30: mov    rdi,r12
    0x2c5ea33: mov    rsi,rbx
    0x2c5ea36: call   1ea1100 <Types::StaticArray<GameCore::FeatureTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5ea3b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5ea3e: je     2c5ea80
    0x2c5ea40: mov    rdi,r12
    0x2c5ea43: mov    rsi,rbx
    0x2c5ea46: call   1ea1100 <Types::StaticArray<GameCore::FeatureTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5ea4b: mov    esi,DWORD PTR [rax]
    0x2c5ea4d: mov    rdi,r15
    0x2c5ea50: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x2c5ea55: test   rax,rax
    0x2c5ea58: je     2c5ea80
    0x2c5ea5a: mov    rdi,rax
    0x2c5ea5d: call   1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x2c5ea62: mov    r13,rax
    0x2c5ea65: mov    rdi,r14
    0x2c5ea68: mov    rsi,rbx
    0x2c5ea6b: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5ea70: mov    rdi,rax
    0x2c5ea73: mov    rsi,r13
    0x2c5ea76: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5ea7b: jmp    2c5ea93
    0x2c5ea7d: nop    DWORD PTR [rax]
    0x2c5ea80: mov    rdi,r14
    0x2c5ea83: mov    rsi,rbx
    0x2c5ea86: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5ea8b: mov    rdi,rax
    0x2c5ea8e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5ea93: add    rbx,0x1
    0x2c5ea97: mov    rdi,r12
    0x2c5ea9a: call   1eb9c10 <Types::StaticArray<GameCore::FeatureTypes, 64ul>::size() const@plt>
    0x2c5ea9f: mov    eax,eax
    0x2c5eaa1: cmp    rbx,rax
    0x2c5eaa4: jb     2c5ea30
    0x2c5eaa6: pop    rbx
    0x2c5eaa7: pop    r12
    0x2c5eaa9: pop    r13
    0x2c5eaab: pop    r14
    0x2c5eaad: pop    r15
    0x2c5eaaf: ret
    */
    xp2::unimplemented(0x2c5ea00);
}

// XP2 pending 0x2c5eb20
Serialization::OStream & ResolutionFeatureTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5eb20: push   rbp
    0x2c5eb21: push   r14
    0x2c5eb23: push   rbx
    0x2c5eb24: sub    rsp,0x10
    0x2c5eb28: mov    rbx,rsi
    0x2c5eb2b: mov    r14,rdi
    0x2c5eb2e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5eb36: lea    rsi,[rsp+0xc]
    0x2c5eb3b: mov    rdi,rbx
    0x2c5eb3e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5eb43: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5eb47: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c5eb4c: mov    rdi,rbx
    0x2c5eb4f: mov    esi,ebp
    0x2c5eb51: mov    rdx,rax
    0x2c5eb54: call   1ed44b0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x2c5eb59: lea    rsi,[r14+0x110]
    0x2c5eb60: mov    rdi,rbx
    0x2c5eb63: call   1f27d80 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5eb68: lea    rsi,[r14+0xc]
    0x2c5eb6c: mov    rdi,rbx
    0x2c5eb6f: call   1eb0bd0 <Serialization::OStream& Serialization::operator<< <GameCore::FeatureTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::FeatureTypes, 64ul> const&)@plt>
    0x2c5eb74: mov    rax,rbx
    0x2c5eb77: add    rsp,0x10
    0x2c5eb7b: pop    rbx
    0x2c5eb7c: pop    r14
    0x2c5eb7e: pop    rbp
    0x2c5eb7f: ret
    */
    xp2::unimplemented(0x2c5eb20);
}

// XP2 pending 0x2c5eb80
Serialization::IStream & ResolutionFeatureTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5eb80: push   r14
    0x2c5eb82: push   rbx
    0x2c5eb83: sub    rsp,0x18
    0x2c5eb87: mov    r14,rsi
    0x2c5eb8a: mov    rbx,rdi
    0x2c5eb8d: lea    rsi,[rsp+0xc]
    0x2c5eb92: mov    rdi,r14
    0x2c5eb95: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5eb9a: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c5eb9f: mov    rdi,r14
    0x2c5eba2: mov    rsi,rax
    0x2c5eba5: call   1eb5320 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x2c5ebaa: mov    DWORD PTR [rbx+0x8],eax
    0x2c5ebad: lea    rsi,[rbx+0x110]
    0x2c5ebb4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5ebb8: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5ebc0: lea    rcx,[rsp+0x14]
    0x2c5ebc5: mov    rdi,r14
    0x2c5ebc8: mov    r8,rsi
    0x2c5ebcb: call   1f1f210 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5ebd0: add    rbx,0xc
    0x2c5ebd4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5ebd8: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5ebe0: lea    rcx,[rsp+0x10]
    0x2c5ebe5: mov    rdi,r14
    0x2c5ebe8: mov    rsi,rbx
    0x2c5ebeb: mov    r8,rbx
    0x2c5ebee: call   1f21a60 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::FeatureTypes, 64ul>, Types::StaticArray<GameCore::FeatureTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::FeatureTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::FeatureTypes, 64ul>&)@plt>
    0x2c5ebf3: mov    rax,r14
    0x2c5ebf6: add    rsp,0x18
    0x2c5ebfa: pop    rbx
    0x2c5ebfb: pop    r14
    0x2c5ebfd: ret
    */
    xp2::unimplemented(0x2c5eb80);
}

// XP2 pending 0x2c5f590
ResolutionFeatureTarget::ResolutionFeatureTarget() {
    /* XP2 assembly
    0x2c5f590: push   rbx
    0x2c5f591: mov    rbx,rdi
    0x2c5f594: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f599: mov    rax,QWORD PTR [rip+0xeb44f8]        # 3b13a98 <vtable for GameCore::Congress::ResolutionFeatureTarget+0x2a750>
    0x2c5f5a0: add    rax,0x10
    0x2c5f5a4: mov    QWORD PTR [rbx],rax
    0x2c5f5a7: add    rbx,0x110
    0x2c5f5ae: mov    rdi,rbx
    0x2c5f5b1: pop    rbx
    0x2c5f5b2: jmp    1e6a3a0 <Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    xp2::unimplemented(0x2c5f590);
}

// XP2 pending 0x2c63be0
ResolutionFeatureTarget::~ResolutionFeatureTarget() {
    /* XP2 assembly
    0x2c63be0: mov    rax,QWORD PTR [rip+0xeafeb1]        # 3b13a98 <vtable for GameCore::Congress::ResolutionFeatureTarget+0x2a750>
    0x2c63be7: add    rax,0x10
    0x2c63beb: mov    QWORD PTR [rdi],rax
    0x2c63bee: add    rdi,0x110
    0x2c63bf5: jmp    1f76640 <Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x2c63be0);
}

} // namespace xp2::GameCore::Congress
