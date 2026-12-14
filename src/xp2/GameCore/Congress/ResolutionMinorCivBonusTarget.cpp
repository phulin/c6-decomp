#include "xp2/GameCore/Congress/ResolutionMinorCivBonusTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c5c9b0
String::Basic ResolutionMinorCivBonusTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5c9b0: push   r14
    0x2c5c9b2: push   rbx
    0x2c5c9b3: push   rax
    0x2c5c9b4: mov    rbx,rsi
    0x2c5c9b7: mov    r14,rdi
    0x2c5c9ba: call   1e21ee0 <GameCore::Definitions::GetMinorCivBonusDefinitions()@plt>
    0x2c5c9bf: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5c9c2: mov    rdi,rax
    0x2c5c9c5: call   1e3e090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::Find(unsigned int) const@plt>
    0x2c5c9ca: test   rax,rax
    0x2c5c9cd: je     2c5c9e4
    0x2c5c9cf: mov    rdi,rax
    0x2c5c9d2: call   1e25ea0 <GameCore::Definition::MinorCivBonus::GetName() const@plt>
    0x2c5c9d7: mov    rdi,r14
    0x2c5c9da: mov    rsi,rax
    0x2c5c9dd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5c9e2: jmp    2c5c9ec
    0x2c5c9e4: mov    rdi,r14
    0x2c5c9e7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5c9ec: mov    rax,r14
    0x2c5c9ef: add    rsp,0x8
    0x2c5c9f3: pop    rbx
    0x2c5c9f4: pop    r14
    0x2c5c9f6: ret
    */
    xp2::unimplemented(0x2c5c9b0);
}

// XP2 pending 0x2c5cb10
void ResolutionMinorCivBonusTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5cb10: push   rbp
    0x2c5cb11: push   r15
    0x2c5cb13: push   r14
    0x2c5cb15: push   r13
    0x2c5cb17: push   r12
    0x2c5cb19: push   rbx
    0x2c5cb1a: push   rax
    0x2c5cb1b: mov    r14,rdx
    0x2c5cb1e: mov    ebp,esi
    0x2c5cb20: mov    rbx,rdi
    0x2c5cb23: mov    rdi,r14
    0x2c5cb26: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5cb2b: call   1e21ee0 <GameCore::Definitions::GetMinorCivBonusDefinitions()@plt>
    0x2c5cb30: mov    r15,rax
    0x2c5cb33: add    rbx,0x110
    0x2c5cb3a: movsxd rsi,ebp
    0x2c5cb3d: mov    rdi,rbx
    0x2c5cb40: call   1edca60 <Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5cb45: mov    rbp,rax
    0x2c5cb48: mov    rdi,rbp
    0x2c5cb4b: call   1ea1480 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5cb50: mov    rbx,rax
    0x2c5cb53: mov    rdi,rbp
    0x2c5cb56: call   1fb33b0 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5cb5b: mov    r12,rax
    0x2c5cb5e: cmp    rbx,r12
    0x2c5cb61: je     2c5cbae
    0x2c5cb63: mov    r13,rsp
    0x2c5cb66: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5cb70: mov    esi,DWORD PTR [rbx]
    0x2c5cb72: mov    rdi,r15
    0x2c5cb75: call   1f1ee50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::At(unsigned int) const@plt>
    0x2c5cb7a: test   rax,rax
    0x2c5cb7d: je     2c5cba5
    0x2c5cb7f: mov    rdi,rax
    0x2c5cb82: call   1e925f0 <GameCore::Definition::MinorCivBonus::GetMinorCivBonusType() const@plt>
    0x2c5cb87: mov    rdi,r13
    0x2c5cb8a: mov    rsi,rax
    0x2c5cb8d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5cb92: mov    rdi,r14
    0x2c5cb95: mov    rsi,r13
    0x2c5cb98: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5cb9d: mov    rdi,r13
    0x2c5cba0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5cba5: add    rbx,0x4
    0x2c5cba9: cmp    r12,rbx
    0x2c5cbac: jne    2c5cb70
    0x2c5cbae: add    rsp,0x8
    0x2c5cbb2: pop    rbx
    0x2c5cbb3: pop    r12
    0x2c5cbb5: pop    r13
    0x2c5cbb7: pop    r14
    0x2c5cbb9: pop    r15
    0x2c5cbbb: pop    rbp
    0x2c5cbbc: ret
    0x2c5cbbd: mov    rbx,rax
    0x2c5cbc0: mov    rdi,rsp
    0x2c5cbc3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5cbc8: mov    rdi,rbx
    0x2c5cbcb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5cb10);
}

// XP2 pending 0x2c5cbd0
void ResolutionMinorCivBonusTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5cbd0: push   rbp
    0x2c5cbd1: push   r15
    0x2c5cbd3: push   r14
    0x2c5cbd5: push   r13
    0x2c5cbd7: push   r12
    0x2c5cbd9: push   rbx
    0x2c5cbda: push   rax
    0x2c5cbdb: mov    r14,rdx
    0x2c5cbde: mov    ebp,esi
    0x2c5cbe0: mov    rbx,rdi
    0x2c5cbe3: mov    rdi,r14
    0x2c5cbe6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5cbeb: call   1e21ee0 <GameCore::Definitions::GetMinorCivBonusDefinitions()@plt>
    0x2c5cbf0: mov    r15,rax
    0x2c5cbf3: add    rbx,0x110
    0x2c5cbfa: movsxd rsi,ebp
    0x2c5cbfd: mov    rdi,rbx
    0x2c5cc00: call   1edca60 <Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5cc05: mov    rbp,rax
    0x2c5cc08: mov    rdi,rbp
    0x2c5cc0b: call   1ea1480 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5cc10: mov    rbx,rax
    0x2c5cc13: mov    rdi,rbp
    0x2c5cc16: call   1fb33b0 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5cc1b: mov    r12,rax
    0x2c5cc1e: cmp    rbx,r12
    0x2c5cc21: je     2c5cc6e
    0x2c5cc23: mov    r13,rsp
    0x2c5cc26: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5cc30: mov    esi,DWORD PTR [rbx]
    0x2c5cc32: mov    rdi,r15
    0x2c5cc35: call   1f1ee50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::At(unsigned int) const@plt>
    0x2c5cc3a: test   rax,rax
    0x2c5cc3d: je     2c5cc65
    0x2c5cc3f: mov    rdi,rax
    0x2c5cc42: call   1e25ea0 <GameCore::Definition::MinorCivBonus::GetName() const@plt>
    0x2c5cc47: mov    rdi,r13
    0x2c5cc4a: mov    rsi,rax
    0x2c5cc4d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5cc52: mov    rdi,r14
    0x2c5cc55: mov    rsi,r13
    0x2c5cc58: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5cc5d: mov    rdi,r13
    0x2c5cc60: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5cc65: add    rbx,0x4
    0x2c5cc69: cmp    r12,rbx
    0x2c5cc6c: jne    2c5cc30
    0x2c5cc6e: add    rsp,0x8
    0x2c5cc72: pop    rbx
    0x2c5cc73: pop    r12
    0x2c5cc75: pop    r13
    0x2c5cc77: pop    r14
    0x2c5cc79: pop    r15
    0x2c5cc7b: pop    rbp
    0x2c5cc7c: ret
    0x2c5cc7d: mov    rbx,rax
    0x2c5cc80: mov    rdi,rsp
    0x2c5cc83: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5cc88: mov    rdi,rbx
    0x2c5cc8b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5cbd0);
}

// XP2 pending 0x2c5ce40
void ResolutionMinorCivBonusTarget::GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c5ce40: push   r15
    0x2c5ce42: push   r14
    0x2c5ce44: push   r13
    0x2c5ce46: push   r12
    0x2c5ce48: push   rbx
    0x2c5ce49: mov    r14,rsi
    0x2c5ce4c: mov    r12,rdi
    0x2c5ce4f: call   1e21ee0 <GameCore::Definitions::GetMinorCivBonusDefinitions()@plt>
    0x2c5ce54: mov    r15,rax
    0x2c5ce57: add    r12,0xc
    0x2c5ce5b: mov    rdi,r12
    0x2c5ce5e: call   1f35140 <Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>::size() const@plt>
    0x2c5ce63: test   eax,eax
    0x2c5ce65: je     2c5cee6
    0x2c5ce67: xor    ebx,ebx
    0x2c5ce69: nop    DWORD PTR [rax+0x0]
    0x2c5ce70: mov    rdi,r12
    0x2c5ce73: mov    rsi,rbx
    0x2c5ce76: call   1e9b6b0 <Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5ce7b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5ce7e: je     2c5cec0
    0x2c5ce80: mov    rdi,r12
    0x2c5ce83: mov    rsi,rbx
    0x2c5ce86: call   1e9b6b0 <Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5ce8b: mov    esi,DWORD PTR [rax]
    0x2c5ce8d: mov    rdi,r15
    0x2c5ce90: call   1f1ee50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::At(unsigned int) const@plt>
    0x2c5ce95: test   rax,rax
    0x2c5ce98: je     2c5cec0
    0x2c5ce9a: mov    rdi,rax
    0x2c5ce9d: call   1e25ea0 <GameCore::Definition::MinorCivBonus::GetName() const@plt>
    0x2c5cea2: mov    r13,rax
    0x2c5cea5: mov    rdi,r14
    0x2c5cea8: mov    rsi,rbx
    0x2c5ceab: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5ceb0: mov    rdi,rax
    0x2c5ceb3: mov    rsi,r13
    0x2c5ceb6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5cebb: jmp    2c5ced3
    0x2c5cebd: nop    DWORD PTR [rax]
    0x2c5cec0: mov    rdi,r14
    0x2c5cec3: mov    rsi,rbx
    0x2c5cec6: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5cecb: mov    rdi,rax
    0x2c5cece: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5ced3: add    rbx,0x1
    0x2c5ced7: mov    rdi,r12
    0x2c5ceda: call   1f35140 <Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>::size() const@plt>
    0x2c5cedf: mov    eax,eax
    0x2c5cee1: cmp    rbx,rax
    0x2c5cee4: jb     2c5ce70
    0x2c5cee6: pop    rbx
    0x2c5cee7: pop    r12
    0x2c5cee9: pop    r13
    0x2c5ceeb: pop    r14
    0x2c5ceed: pop    r15
    0x2c5ceef: ret
    */
    xp2::unimplemented(0x2c5ce40);
}

// XP2 pending 0x2c5cf60
Serialization::OStream & ResolutionMinorCivBonusTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5cf60: push   rbp
    0x2c5cf61: push   r14
    0x2c5cf63: push   rbx
    0x2c5cf64: sub    rsp,0x10
    0x2c5cf68: mov    rbx,rsi
    0x2c5cf6b: mov    r14,rdi
    0x2c5cf6e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5cf76: lea    rsi,[rsp+0xc]
    0x2c5cf7b: mov    rdi,rbx
    0x2c5cf7e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5cf83: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5cf87: call   1e21ee0 <GameCore::Definitions::GetMinorCivBonusDefinitions()@plt>
    0x2c5cf8c: mov    rdi,rbx
    0x2c5cf8f: mov    esi,ebp
    0x2c5cf91: mov    rdx,rax
    0x2c5cf94: call   1f0b6e0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> const&)@plt>
    0x2c5cf99: lea    rsi,[r14+0x110]
    0x2c5cfa0: mov    rdi,rbx
    0x2c5cfa3: call   1fb2980 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5cfa8: lea    rsi,[r14+0xc]
    0x2c5cfac: mov    rdi,rbx
    0x2c5cfaf: call   1ea8b20 <Serialization::OStream& Serialization::operator<< <GameCore::MinorCivBonusTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul> const&)@plt>
    0x2c5cfb4: mov    rax,rbx
    0x2c5cfb7: add    rsp,0x10
    0x2c5cfbb: pop    rbx
    0x2c5cfbc: pop    r14
    0x2c5cfbe: pop    rbp
    0x2c5cfbf: ret
    */
    xp2::unimplemented(0x2c5cf60);
}

// XP2 pending 0x2c5cfc0
Serialization::IStream & ResolutionMinorCivBonusTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5cfc0: push   r14
    0x2c5cfc2: push   rbx
    0x2c5cfc3: sub    rsp,0x18
    0x2c5cfc7: mov    r14,rsi
    0x2c5cfca: mov    rbx,rdi
    0x2c5cfcd: lea    rsi,[rsp+0xc]
    0x2c5cfd2: mov    rdi,r14
    0x2c5cfd5: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5cfda: call   1e21ee0 <GameCore::Definitions::GetMinorCivBonusDefinitions()@plt>
    0x2c5cfdf: mov    rdi,r14
    0x2c5cfe2: mov    rsi,rax
    0x2c5cfe5: call   1fa9550 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> const&)@plt>
    0x2c5cfea: mov    DWORD PTR [rbx+0x8],eax
    0x2c5cfed: lea    rsi,[rbx+0x110]
    0x2c5cff4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5cff8: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5d000: lea    rcx,[rsp+0x14]
    0x2c5d005: mov    rdi,r14
    0x2c5d008: mov    r8,rsi
    0x2c5d00b: call   1f988f0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5d010: add    rbx,0xc
    0x2c5d014: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5d018: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5d020: lea    rcx,[rsp+0x10]
    0x2c5d025: mov    rdi,r14
    0x2c5d028: mov    rsi,rbx
    0x2c5d02b: mov    r8,rbx
    0x2c5d02e: call   1f8aa50 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>, Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>&)@plt>
    0x2c5d033: mov    rax,r14
    0x2c5d036: add    rsp,0x18
    0x2c5d03a: pop    rbx
    0x2c5d03b: pop    r14
    0x2c5d03d: ret
    */
    xp2::unimplemented(0x2c5cfc0);
}

// XP2 pending 0x2c5f4d0
ResolutionMinorCivBonusTarget::ResolutionMinorCivBonusTarget() {
    /* XP2 assembly
    0x2c5f4d0: push   rbx
    0x2c5f4d1: mov    rbx,rdi
    0x2c5f4d4: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f4d9: mov    rax,QWORD PTR [rip+0xea96a8]        # 3b08b88 <vtable for GameCore::Congress::ResolutionMinorCivBonusTarget+0x1fec0>
    0x2c5f4e0: add    rax,0x10
    0x2c5f4e4: mov    QWORD PTR [rbx],rax
    0x2c5f4e7: add    rbx,0x110
    0x2c5f4ee: mov    rdi,rbx
    0x2c5f4f1: pop    rbx
    0x2c5f4f2: jmp    1e0b220 <Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    xp2::unimplemented(0x2c5f4d0);
}

// XP2 pending 0x2c636e0
ResolutionMinorCivBonusTarget::~ResolutionMinorCivBonusTarget() {
    /* XP2 assembly
    0x2c636e0: mov    rax,QWORD PTR [rip+0xea54a1]        # 3b08b88 <vtable for GameCore::Congress::ResolutionMinorCivBonusTarget+0x1fec0>
    0x2c636e7: add    rax,0x10
    0x2c636eb: mov    QWORD PTR [rdi],rax
    0x2c636ee: add    rdi,0x110
    0x2c636f5: jmp    1efca00 <Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x2c636e0);
}

} // namespace xp2::GameCore::Congress
