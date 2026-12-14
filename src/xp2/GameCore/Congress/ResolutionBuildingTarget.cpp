#include "xp2/GameCore/Congress/ResolutionBuildingTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c5de80
String::Basic ResolutionBuildingTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5de80: push   r14
    0x2c5de82: push   rbx
    0x2c5de83: push   rax
    0x2c5de84: mov    rbx,rsi
    0x2c5de87: mov    r14,rdi
    0x2c5de8a: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c5de8f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5de92: mov    rdi,rax
    0x2c5de95: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x2c5de9a: test   rax,rax
    0x2c5de9d: je     2c5deb4
    0x2c5de9f: mov    rdi,rax
    0x2c5dea2: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x2c5dea7: mov    rdi,r14
    0x2c5deaa: mov    rsi,rax
    0x2c5dead: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5deb2: jmp    2c5debc
    0x2c5deb4: mov    rdi,r14
    0x2c5deb7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5debc: mov    rax,r14
    0x2c5debf: add    rsp,0x8
    0x2c5dec3: pop    rbx
    0x2c5dec4: pop    r14
    0x2c5dec6: ret
    */
    xp2::unimplemented(0x2c5de80);
}

// XP2 pending 0x2c5dfe0
void ResolutionBuildingTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5dfe0: push   rbp
    0x2c5dfe1: push   r15
    0x2c5dfe3: push   r14
    0x2c5dfe5: push   r13
    0x2c5dfe7: push   r12
    0x2c5dfe9: push   rbx
    0x2c5dfea: push   rax
    0x2c5dfeb: mov    r14,rdx
    0x2c5dfee: mov    ebp,esi
    0x2c5dff0: mov    rbx,rdi
    0x2c5dff3: mov    rdi,r14
    0x2c5dff6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5dffb: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c5e000: mov    r15,rax
    0x2c5e003: add    rbx,0x110
    0x2c5e00a: movsxd rsi,ebp
    0x2c5e00d: mov    rdi,rbx
    0x2c5e010: call   1f53e10 <Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5e015: mov    rbp,rax
    0x2c5e018: mov    rdi,rbp
    0x2c5e01b: call   1f28270 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5e020: mov    rbx,rax
    0x2c5e023: mov    rdi,rbp
    0x2c5e026: call   1e3f9c0 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5e02b: mov    r12,rax
    0x2c5e02e: cmp    rbx,r12
    0x2c5e031: je     2c5e07e
    0x2c5e033: mov    r13,rsp
    0x2c5e036: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5e040: mov    esi,DWORD PTR [rbx]
    0x2c5e042: mov    rdi,r15
    0x2c5e045: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2c5e04a: test   rax,rax
    0x2c5e04d: je     2c5e075
    0x2c5e04f: mov    rdi,rax
    0x2c5e052: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x2c5e057: mov    rdi,r13
    0x2c5e05a: mov    rsi,rax
    0x2c5e05d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5e062: mov    rdi,r14
    0x2c5e065: mov    rsi,r13
    0x2c5e068: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5e06d: mov    rdi,r13
    0x2c5e070: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5e075: add    rbx,0x4
    0x2c5e079: cmp    r12,rbx
    0x2c5e07c: jne    2c5e040
    0x2c5e07e: add    rsp,0x8
    0x2c5e082: pop    rbx
    0x2c5e083: pop    r12
    0x2c5e085: pop    r13
    0x2c5e087: pop    r14
    0x2c5e089: pop    r15
    0x2c5e08b: pop    rbp
    0x2c5e08c: ret
    0x2c5e08d: mov    rbx,rax
    0x2c5e090: mov    rdi,rsp
    0x2c5e093: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5e098: mov    rdi,rbx
    0x2c5e09b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5dfe0);
}

// XP2 pending 0x2c5e0a0
void ResolutionBuildingTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5e0a0: push   rbp
    0x2c5e0a1: push   r15
    0x2c5e0a3: push   r14
    0x2c5e0a5: push   r13
    0x2c5e0a7: push   r12
    0x2c5e0a9: push   rbx
    0x2c5e0aa: push   rax
    0x2c5e0ab: mov    r14,rdx
    0x2c5e0ae: mov    ebp,esi
    0x2c5e0b0: mov    rbx,rdi
    0x2c5e0b3: mov    rdi,r14
    0x2c5e0b6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5e0bb: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c5e0c0: mov    r15,rax
    0x2c5e0c3: add    rbx,0x110
    0x2c5e0ca: movsxd rsi,ebp
    0x2c5e0cd: mov    rdi,rbx
    0x2c5e0d0: call   1f53e10 <Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5e0d5: mov    rbp,rax
    0x2c5e0d8: mov    rdi,rbp
    0x2c5e0db: call   1f28270 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5e0e0: mov    rbx,rax
    0x2c5e0e3: mov    rdi,rbp
    0x2c5e0e6: call   1e3f9c0 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5e0eb: mov    r12,rax
    0x2c5e0ee: cmp    rbx,r12
    0x2c5e0f1: je     2c5e13e
    0x2c5e0f3: mov    r13,rsp
    0x2c5e0f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5e100: mov    esi,DWORD PTR [rbx]
    0x2c5e102: mov    rdi,r15
    0x2c5e105: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2c5e10a: test   rax,rax
    0x2c5e10d: je     2c5e135
    0x2c5e10f: mov    rdi,rax
    0x2c5e112: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x2c5e117: mov    rdi,r13
    0x2c5e11a: mov    rsi,rax
    0x2c5e11d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5e122: mov    rdi,r14
    0x2c5e125: mov    rsi,r13
    0x2c5e128: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5e12d: mov    rdi,r13
    0x2c5e130: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5e135: add    rbx,0x4
    0x2c5e139: cmp    r12,rbx
    0x2c5e13c: jne    2c5e100
    0x2c5e13e: add    rsp,0x8
    0x2c5e142: pop    rbx
    0x2c5e143: pop    r12
    0x2c5e145: pop    r13
    0x2c5e147: pop    r14
    0x2c5e149: pop    r15
    0x2c5e14b: pop    rbp
    0x2c5e14c: ret
    0x2c5e14d: mov    rbx,rax
    0x2c5e150: mov    rdi,rsp
    0x2c5e153: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5e158: mov    rdi,rbx
    0x2c5e15b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5e0a0);
}

// XP2 pending 0x2c5e310
void ResolutionBuildingTarget::GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c5e310: push   r15
    0x2c5e312: push   r14
    0x2c5e314: push   r13
    0x2c5e316: push   r12
    0x2c5e318: push   rbx
    0x2c5e319: mov    r14,rsi
    0x2c5e31c: mov    r12,rdi
    0x2c5e31f: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c5e324: mov    r15,rax
    0x2c5e327: add    r12,0xc
    0x2c5e32b: mov    rdi,r12
    0x2c5e32e: call   1eb6080 <Types::StaticArray<GameCore::BuildingTypes, 64ul>::size() const@plt>
    0x2c5e333: test   eax,eax
    0x2c5e335: je     2c5e3b6
    0x2c5e337: xor    ebx,ebx
    0x2c5e339: nop    DWORD PTR [rax+0x0]
    0x2c5e340: mov    rdi,r12
    0x2c5e343: mov    rsi,rbx
    0x2c5e346: call   1f32570 <Types::StaticArray<GameCore::BuildingTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5e34b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5e34e: je     2c5e390
    0x2c5e350: mov    rdi,r12
    0x2c5e353: mov    rsi,rbx
    0x2c5e356: call   1f32570 <Types::StaticArray<GameCore::BuildingTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5e35b: mov    esi,DWORD PTR [rax]
    0x2c5e35d: mov    rdi,r15
    0x2c5e360: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2c5e365: test   rax,rax
    0x2c5e368: je     2c5e390
    0x2c5e36a: mov    rdi,rax
    0x2c5e36d: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x2c5e372: mov    r13,rax
    0x2c5e375: mov    rdi,r14
    0x2c5e378: mov    rsi,rbx
    0x2c5e37b: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5e380: mov    rdi,rax
    0x2c5e383: mov    rsi,r13
    0x2c5e386: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5e38b: jmp    2c5e3a3
    0x2c5e38d: nop    DWORD PTR [rax]
    0x2c5e390: mov    rdi,r14
    0x2c5e393: mov    rsi,rbx
    0x2c5e396: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5e39b: mov    rdi,rax
    0x2c5e39e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5e3a3: add    rbx,0x1
    0x2c5e3a7: mov    rdi,r12
    0x2c5e3aa: call   1eb6080 <Types::StaticArray<GameCore::BuildingTypes, 64ul>::size() const@plt>
    0x2c5e3af: mov    eax,eax
    0x2c5e3b1: cmp    rbx,rax
    0x2c5e3b4: jb     2c5e340
    0x2c5e3b6: pop    rbx
    0x2c5e3b7: pop    r12
    0x2c5e3b9: pop    r13
    0x2c5e3bb: pop    r14
    0x2c5e3bd: pop    r15
    0x2c5e3bf: ret
    */
    xp2::unimplemented(0x2c5e310);
}

// XP2 pending 0x2c5e430
Serialization::OStream & ResolutionBuildingTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5e430: push   rbp
    0x2c5e431: push   r14
    0x2c5e433: push   rbx
    0x2c5e434: sub    rsp,0x10
    0x2c5e438: mov    rbx,rsi
    0x2c5e43b: mov    r14,rdi
    0x2c5e43e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5e446: lea    rsi,[rsp+0xc]
    0x2c5e44b: mov    rdi,rbx
    0x2c5e44e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5e453: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5e457: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c5e45c: mov    rdi,rbx
    0x2c5e45f: mov    esi,ebp
    0x2c5e461: mov    rdx,rax
    0x2c5e464: call   1e5d6a0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x2c5e469: lea    rsi,[r14+0x110]
    0x2c5e470: mov    rdi,rbx
    0x2c5e473: call   1fb4170 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5e478: lea    rsi,[r14+0xc]
    0x2c5e47c: mov    rdi,rbx
    0x2c5e47f: call   1e82540 <Serialization::OStream& Serialization::operator<< <GameCore::BuildingTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::BuildingTypes, 64ul> const&)@plt>
    0x2c5e484: mov    rax,rbx
    0x2c5e487: add    rsp,0x10
    0x2c5e48b: pop    rbx
    0x2c5e48c: pop    r14
    0x2c5e48e: pop    rbp
    0x2c5e48f: ret
    */
    xp2::unimplemented(0x2c5e430);
}

// XP2 pending 0x2c5e490
Serialization::IStream & ResolutionBuildingTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5e490: push   r14
    0x2c5e492: push   rbx
    0x2c5e493: sub    rsp,0x18
    0x2c5e497: mov    r14,rsi
    0x2c5e49a: mov    rbx,rdi
    0x2c5e49d: lea    rsi,[rsp+0xc]
    0x2c5e4a2: mov    rdi,r14
    0x2c5e4a5: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5e4aa: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c5e4af: mov    rdi,r14
    0x2c5e4b2: mov    rsi,rax
    0x2c5e4b5: call   1ed4500 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x2c5e4ba: mov    DWORD PTR [rbx+0x8],eax
    0x2c5e4bd: lea    rsi,[rbx+0x110]
    0x2c5e4c4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5e4c8: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5e4d0: lea    rcx,[rsp+0x14]
    0x2c5e4d5: mov    rdi,r14
    0x2c5e4d8: mov    r8,rsi
    0x2c5e4db: call   1efe910 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5e4e0: add    rbx,0xc
    0x2c5e4e4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5e4e8: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5e4f0: lea    rcx,[rsp+0x10]
    0x2c5e4f5: mov    rdi,r14
    0x2c5e4f8: mov    rsi,rbx
    0x2c5e4fb: mov    r8,rbx
    0x2c5e4fe: call   1fae4a0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::BuildingTypes, 64ul>, Types::StaticArray<GameCore::BuildingTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::BuildingTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::BuildingTypes, 64ul>&)@plt>
    0x2c5e503: mov    rax,r14
    0x2c5e506: add    rsp,0x18
    0x2c5e50a: pop    rbx
    0x2c5e50b: pop    r14
    0x2c5e50d: ret
    */
    xp2::unimplemented(0x2c5e490);
}

// XP2 pending 0x2c5f560
ResolutionBuildingTarget::ResolutionBuildingTarget() {
    /* XP2 assembly
    0x2c5f560: push   rbx
    0x2c5f561: mov    rbx,rdi
    0x2c5f564: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f569: mov    rax,QWORD PTR [rip+0xebe0a8]        # 3b1d618 <vtable for GameCore::Congress::ResolutionBuildingTarget+0x34470>
    0x2c5f570: add    rax,0x10
    0x2c5f574: mov    QWORD PTR [rbx],rax
    0x2c5f577: add    rbx,0x110
    0x2c5f57e: mov    rdi,rbx
    0x2c5f581: pop    rbx
    0x2c5f582: jmp    1eaf510 <Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    xp2::unimplemented(0x2c5f560);
}

// XP2 pending 0x2c63aa0
ResolutionBuildingTarget::~ResolutionBuildingTarget() {
    /* XP2 assembly
    0x2c63aa0: mov    rax,QWORD PTR [rip+0xeb9b71]        # 3b1d618 <vtable for GameCore::Congress::ResolutionBuildingTarget+0x34470>
    0x2c63aa7: add    rax,0x10
    0x2c63aab: mov    QWORD PTR [rdi],rax
    0x2c63aae: add    rdi,0x110
    0x2c63ab5: jmp    1f41cd0 <Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x2c63aa0);
}

} // namespace xp2::GameCore::Congress
