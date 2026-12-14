#include "xp2/GameCore/Congress/ResolutionGreatWorkObjectTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c5bbd0
String::Basic ResolutionGreatWorkObjectTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5bbd0: push   r14
    0x2c5bbd2: push   rbx
    0x2c5bbd3: push   rax
    0x2c5bbd4: mov    rbx,rsi
    0x2c5bbd7: mov    r14,rdi
    0x2c5bbda: call   1e72310 <GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()@plt>
    0x2c5bbdf: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5bbe2: mov    rdi,rax
    0x2c5bbe5: call   1e357d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::Find(unsigned int) const@plt>
    0x2c5bbea: test   rax,rax
    0x2c5bbed: je     2c5bc04
    0x2c5bbef: mov    rdi,rax
    0x2c5bbf2: call   1eb98c0 <GameCore::Definition::GreatWorkObjectType::GetName() const@plt>
    0x2c5bbf7: mov    rdi,r14
    0x2c5bbfa: mov    rsi,rax
    0x2c5bbfd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5bc02: jmp    2c5bc0c
    0x2c5bc04: mov    rdi,r14
    0x2c5bc07: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5bc0c: mov    rax,r14
    0x2c5bc0f: add    rsp,0x8
    0x2c5bc13: pop    rbx
    0x2c5bc14: pop    r14
    0x2c5bc16: ret
    */
    xp2::unimplemented(0x2c5bbd0);
}

// XP2 pending 0x2c5bd30
void ResolutionGreatWorkObjectTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5bd30: push   rbp
    0x2c5bd31: push   r15
    0x2c5bd33: push   r14
    0x2c5bd35: push   r13
    0x2c5bd37: push   r12
    0x2c5bd39: push   rbx
    0x2c5bd3a: push   rax
    0x2c5bd3b: mov    r14,rdx
    0x2c5bd3e: mov    ebp,esi
    0x2c5bd40: mov    rbx,rdi
    0x2c5bd43: mov    rdi,r14
    0x2c5bd46: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5bd4b: call   1e72310 <GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()@plt>
    0x2c5bd50: mov    r15,rax
    0x2c5bd53: add    rbx,0x110
    0x2c5bd5a: movsxd rsi,ebp
    0x2c5bd5d: mov    rdi,rbx
    0x2c5bd60: call   1e5e7b0 <Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5bd65: mov    rbp,rax
    0x2c5bd68: mov    rdi,rbp
    0x2c5bd6b: call   1ea2820 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5bd70: mov    rbx,rax
    0x2c5bd73: mov    rdi,rbp
    0x2c5bd76: call   1e0d1e0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5bd7b: mov    r12,rax
    0x2c5bd7e: cmp    rbx,r12
    0x2c5bd81: je     2c5bdce
    0x2c5bd83: mov    r13,rsp
    0x2c5bd86: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5bd90: mov    esi,DWORD PTR [rbx]
    0x2c5bd92: mov    rdi,r15
    0x2c5bd95: call   1e2c880 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::At(unsigned int) const@plt>
    0x2c5bd9a: test   rax,rax
    0x2c5bd9d: je     2c5bdc5
    0x2c5bd9f: mov    rdi,rax
    0x2c5bda2: call   1e21480 <GameCore::Definition::GreatWorkObjectType::GetGreatWorkObjectType() const@plt>
    0x2c5bda7: mov    rdi,r13
    0x2c5bdaa: mov    rsi,rax
    0x2c5bdad: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5bdb2: mov    rdi,r14
    0x2c5bdb5: mov    rsi,r13
    0x2c5bdb8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5bdbd: mov    rdi,r13
    0x2c5bdc0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5bdc5: add    rbx,0x4
    0x2c5bdc9: cmp    r12,rbx
    0x2c5bdcc: jne    2c5bd90
    0x2c5bdce: add    rsp,0x8
    0x2c5bdd2: pop    rbx
    0x2c5bdd3: pop    r12
    0x2c5bdd5: pop    r13
    0x2c5bdd7: pop    r14
    0x2c5bdd9: pop    r15
    0x2c5bddb: pop    rbp
    0x2c5bddc: ret
    0x2c5bddd: mov    rbx,rax
    0x2c5bde0: mov    rdi,rsp
    0x2c5bde3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5bde8: mov    rdi,rbx
    0x2c5bdeb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5bd30);
}

// XP2 pending 0x2c5bdf0
void ResolutionGreatWorkObjectTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5bdf0: push   rbp
    0x2c5bdf1: push   r15
    0x2c5bdf3: push   r14
    0x2c5bdf5: push   r13
    0x2c5bdf7: push   r12
    0x2c5bdf9: push   rbx
    0x2c5bdfa: push   rax
    0x2c5bdfb: mov    r14,rdx
    0x2c5bdfe: mov    ebp,esi
    0x2c5be00: mov    rbx,rdi
    0x2c5be03: mov    rdi,r14
    0x2c5be06: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5be0b: call   1e72310 <GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()@plt>
    0x2c5be10: mov    r15,rax
    0x2c5be13: add    rbx,0x110
    0x2c5be1a: movsxd rsi,ebp
    0x2c5be1d: mov    rdi,rbx
    0x2c5be20: call   1e5e7b0 <Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5be25: mov    rbp,rax
    0x2c5be28: mov    rdi,rbp
    0x2c5be2b: call   1ea2820 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5be30: mov    rbx,rax
    0x2c5be33: mov    rdi,rbp
    0x2c5be36: call   1e0d1e0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5be3b: mov    r12,rax
    0x2c5be3e: cmp    rbx,r12
    0x2c5be41: je     2c5be8e
    0x2c5be43: mov    r13,rsp
    0x2c5be46: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5be50: mov    esi,DWORD PTR [rbx]
    0x2c5be52: mov    rdi,r15
    0x2c5be55: call   1e2c880 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::At(unsigned int) const@plt>
    0x2c5be5a: test   rax,rax
    0x2c5be5d: je     2c5be85
    0x2c5be5f: mov    rdi,rax
    0x2c5be62: call   1eb98c0 <GameCore::Definition::GreatWorkObjectType::GetName() const@plt>
    0x2c5be67: mov    rdi,r13
    0x2c5be6a: mov    rsi,rax
    0x2c5be6d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5be72: mov    rdi,r14
    0x2c5be75: mov    rsi,r13
    0x2c5be78: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5be7d: mov    rdi,r13
    0x2c5be80: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5be85: add    rbx,0x4
    0x2c5be89: cmp    r12,rbx
    0x2c5be8c: jne    2c5be50
    0x2c5be8e: add    rsp,0x8
    0x2c5be92: pop    rbx
    0x2c5be93: pop    r12
    0x2c5be95: pop    r13
    0x2c5be97: pop    r14
    0x2c5be99: pop    r15
    0x2c5be9b: pop    rbp
    0x2c5be9c: ret
    0x2c5be9d: mov    rbx,rax
    0x2c5bea0: mov    rdi,rsp
    0x2c5bea3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5bea8: mov    rdi,rbx
    0x2c5beab: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5bdf0);
}

// XP2 pending 0x2c5c060
void ResolutionGreatWorkObjectTarget::GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c5c060: push   r15
    0x2c5c062: push   r14
    0x2c5c064: push   r13
    0x2c5c066: push   r12
    0x2c5c068: push   rbx
    0x2c5c069: mov    r14,rsi
    0x2c5c06c: mov    r12,rdi
    0x2c5c06f: call   1e72310 <GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()@plt>
    0x2c5c074: mov    r15,rax
    0x2c5c077: add    r12,0xc
    0x2c5c07b: mov    rdi,r12
    0x2c5c07e: call   1e59cd0 <Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>::size() const@plt>
    0x2c5c083: test   eax,eax
    0x2c5c085: je     2c5c106
    0x2c5c087: xor    ebx,ebx
    0x2c5c089: nop    DWORD PTR [rax+0x0]
    0x2c5c090: mov    rdi,r12
    0x2c5c093: mov    rsi,rbx
    0x2c5c096: call   1e5b480 <Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5c09b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5c09e: je     2c5c0e0
    0x2c5c0a0: mov    rdi,r12
    0x2c5c0a3: mov    rsi,rbx
    0x2c5c0a6: call   1e5b480 <Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5c0ab: mov    esi,DWORD PTR [rax]
    0x2c5c0ad: mov    rdi,r15
    0x2c5c0b0: call   1e2c880 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::At(unsigned int) const@plt>
    0x2c5c0b5: test   rax,rax
    0x2c5c0b8: je     2c5c0e0
    0x2c5c0ba: mov    rdi,rax
    0x2c5c0bd: call   1eb98c0 <GameCore::Definition::GreatWorkObjectType::GetName() const@plt>
    0x2c5c0c2: mov    r13,rax
    0x2c5c0c5: mov    rdi,r14
    0x2c5c0c8: mov    rsi,rbx
    0x2c5c0cb: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5c0d0: mov    rdi,rax
    0x2c5c0d3: mov    rsi,r13
    0x2c5c0d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5c0db: jmp    2c5c0f3
    0x2c5c0dd: nop    DWORD PTR [rax]
    0x2c5c0e0: mov    rdi,r14
    0x2c5c0e3: mov    rsi,rbx
    0x2c5c0e6: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5c0eb: mov    rdi,rax
    0x2c5c0ee: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5c0f3: add    rbx,0x1
    0x2c5c0f7: mov    rdi,r12
    0x2c5c0fa: call   1e59cd0 <Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>::size() const@plt>
    0x2c5c0ff: mov    eax,eax
    0x2c5c101: cmp    rbx,rax
    0x2c5c104: jb     2c5c090
    0x2c5c106: pop    rbx
    0x2c5c107: pop    r12
    0x2c5c109: pop    r13
    0x2c5c10b: pop    r14
    0x2c5c10d: pop    r15
    0x2c5c10f: ret
    */
    xp2::unimplemented(0x2c5c060);
}

// XP2 pending 0x2c5c180
Serialization::OStream & ResolutionGreatWorkObjectTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5c180: push   rbp
    0x2c5c181: push   r14
    0x2c5c183: push   rbx
    0x2c5c184: sub    rsp,0x10
    0x2c5c188: mov    rbx,rsi
    0x2c5c18b: mov    r14,rdi
    0x2c5c18e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5c196: lea    rsi,[rsp+0xc]
    0x2c5c19b: mov    rdi,rbx
    0x2c5c19e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5c1a3: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5c1a7: call   1e72310 <GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()@plt>
    0x2c5c1ac: mov    rdi,rbx
    0x2c5c1af: mov    esi,ebp
    0x2c5c1b1: mov    rdx,rax
    0x2c5c1b4: call   1fb4b90 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> const&)@plt>
    0x2c5c1b9: lea    rsi,[r14+0x110]
    0x2c5c1c0: mov    rdi,rbx
    0x2c5c1c3: call   1e46900 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5c1c8: lea    rsi,[r14+0xc]
    0x2c5c1cc: mov    rdi,rbx
    0x2c5c1cf: call   1f22890 <Serialization::OStream& Serialization::operator<< <GameCore::GreatWorkObjectTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul> const&)@plt>
    0x2c5c1d4: mov    rax,rbx
    0x2c5c1d7: add    rsp,0x10
    0x2c5c1db: pop    rbx
    0x2c5c1dc: pop    r14
    0x2c5c1de: pop    rbp
    0x2c5c1df: ret
    */
    xp2::unimplemented(0x2c5c180);
}

// XP2 pending 0x2c5c1e0
Serialization::IStream & ResolutionGreatWorkObjectTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5c1e0: push   r14
    0x2c5c1e2: push   rbx
    0x2c5c1e3: sub    rsp,0x18
    0x2c5c1e7: mov    r14,rsi
    0x2c5c1ea: mov    rbx,rdi
    0x2c5c1ed: lea    rsi,[rsp+0xc]
    0x2c5c1f2: mov    rdi,r14
    0x2c5c1f5: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5c1fa: call   1e72310 <GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()@plt>
    0x2c5c1ff: mov    rdi,r14
    0x2c5c202: mov    rsi,rax
    0x2c5c205: call   1eeb5c0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> const&)@plt>
    0x2c5c20a: mov    DWORD PTR [rbx+0x8],eax
    0x2c5c20d: lea    rsi,[rbx+0x110]
    0x2c5c214: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5c218: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5c220: lea    rcx,[rsp+0x14]
    0x2c5c225: mov    rdi,r14
    0x2c5c228: mov    r8,rsi
    0x2c5c22b: call   1e16e00 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5c230: add    rbx,0xc
    0x2c5c234: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5c238: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5c240: lea    rcx,[rsp+0x10]
    0x2c5c245: mov    rdi,r14
    0x2c5c248: mov    rsi,rbx
    0x2c5c24b: mov    r8,rbx
    0x2c5c24e: call   1f1e100 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>, Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>&)@plt>
    0x2c5c253: mov    rax,r14
    0x2c5c256: add    rsp,0x18
    0x2c5c25a: pop    rbx
    0x2c5c25b: pop    r14
    0x2c5c25d: ret
    */
    xp2::unimplemented(0x2c5c1e0);
}

// XP2 pending 0x2c5f470
ResolutionGreatWorkObjectTarget::ResolutionGreatWorkObjectTarget() {
    /* XP2 assembly
    0x2c5f470: push   rbx
    0x2c5f471: mov    rbx,rdi
    0x2c5f474: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f479: mov    rax,QWORD PTR [rip+0xebbc40]        # 3b1b0c0 <vtable for GameCore::Congress::ResolutionGreatWorkObjectTarget+0x32738>
    0x2c5f480: add    rax,0x10
    0x2c5f484: mov    QWORD PTR [rbx],rax
    0x2c5f487: add    rbx,0x110
    0x2c5f48e: mov    rdi,rbx
    0x2c5f491: pop    rbx
    0x2c5f492: jmp    1f9b130 <Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    xp2::unimplemented(0x2c5f470);
}

// XP2 pending 0x2c63460
ResolutionGreatWorkObjectTarget::~ResolutionGreatWorkObjectTarget() {
    /* XP2 assembly
    0x2c63460: mov    rax,QWORD PTR [rip+0xeb7c59]        # 3b1b0c0 <vtable for GameCore::Congress::ResolutionGreatWorkObjectTarget+0x32738>
    0x2c63467: add    rax,0x10
    0x2c6346b: mov    QWORD PTR [rdi],rax
    0x2c6346e: add    rdi,0x110
    0x2c63475: jmp    1e82260 <Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x2c63460);
}

} // namespace xp2::GameCore::Congress
