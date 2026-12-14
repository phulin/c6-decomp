#include "xp2/GameCore/Congress/ResolutionGreatPersonClassTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c5c2c0
String::Basic ResolutionGreatPersonClassTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5c2c0: push   r14
    0x2c5c2c2: push   rbx
    0x2c5c2c3: push   rax
    0x2c5c2c4: mov    rbx,rsi
    0x2c5c2c7: mov    r14,rdi
    0x2c5c2ca: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c5c2cf: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5c2d2: mov    rdi,rax
    0x2c5c2d5: call   1f60e30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::Find(unsigned int) const@plt>
    0x2c5c2da: test   rax,rax
    0x2c5c2dd: je     2c5c2f4
    0x2c5c2df: mov    rdi,rax
    0x2c5c2e2: call   1e88200 <GameCore::Definition::GreatPersonClass::GetName() const@plt>
    0x2c5c2e7: mov    rdi,r14
    0x2c5c2ea: mov    rsi,rax
    0x2c5c2ed: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5c2f2: jmp    2c5c2fc
    0x2c5c2f4: mov    rdi,r14
    0x2c5c2f7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5c2fc: mov    rax,r14
    0x2c5c2ff: add    rsp,0x8
    0x2c5c303: pop    rbx
    0x2c5c304: pop    r14
    0x2c5c306: ret
    */
    xp2::unimplemented(0x2c5c2c0);
}

// XP2 pending 0x2c5c420
void ResolutionGreatPersonClassTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5c420: push   rbp
    0x2c5c421: push   r15
    0x2c5c423: push   r14
    0x2c5c425: push   r13
    0x2c5c427: push   r12
    0x2c5c429: push   rbx
    0x2c5c42a: push   rax
    0x2c5c42b: mov    r14,rdx
    0x2c5c42e: mov    ebp,esi
    0x2c5c430: mov    rbx,rdi
    0x2c5c433: mov    rdi,r14
    0x2c5c436: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5c43b: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c5c440: mov    r15,rax
    0x2c5c443: add    rbx,0x110
    0x2c5c44a: movsxd rsi,ebp
    0x2c5c44d: mov    rdi,rbx
    0x2c5c450: call   1e3ebd0 <Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5c455: mov    rbp,rax
    0x2c5c458: mov    rdi,rbp
    0x2c5c45b: call   1ed0080 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5c460: mov    rbx,rax
    0x2c5c463: mov    rdi,rbp
    0x2c5c466: call   1e64550 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5c46b: mov    r12,rax
    0x2c5c46e: cmp    rbx,r12
    0x2c5c471: je     2c5c4be
    0x2c5c473: mov    r13,rsp
    0x2c5c476: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5c480: mov    esi,DWORD PTR [rbx]
    0x2c5c482: mov    rdi,r15
    0x2c5c485: call   1f58250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::At(unsigned int) const@plt>
    0x2c5c48a: test   rax,rax
    0x2c5c48d: je     2c5c4b5
    0x2c5c48f: mov    rdi,rax
    0x2c5c492: call   1f37600 <GameCore::Definition::GreatPersonClass::GetGreatPersonClassType() const@plt>
    0x2c5c497: mov    rdi,r13
    0x2c5c49a: mov    rsi,rax
    0x2c5c49d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5c4a2: mov    rdi,r14
    0x2c5c4a5: mov    rsi,r13
    0x2c5c4a8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5c4ad: mov    rdi,r13
    0x2c5c4b0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5c4b5: add    rbx,0x4
    0x2c5c4b9: cmp    r12,rbx
    0x2c5c4bc: jne    2c5c480
    0x2c5c4be: add    rsp,0x8
    0x2c5c4c2: pop    rbx
    0x2c5c4c3: pop    r12
    0x2c5c4c5: pop    r13
    0x2c5c4c7: pop    r14
    0x2c5c4c9: pop    r15
    0x2c5c4cb: pop    rbp
    0x2c5c4cc: ret
    0x2c5c4cd: mov    rbx,rax
    0x2c5c4d0: mov    rdi,rsp
    0x2c5c4d3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5c4d8: mov    rdi,rbx
    0x2c5c4db: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5c420);
}

// XP2 pending 0x2c5c4e0
void ResolutionGreatPersonClassTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5c4e0: push   rbp
    0x2c5c4e1: push   r15
    0x2c5c4e3: push   r14
    0x2c5c4e5: push   r13
    0x2c5c4e7: push   r12
    0x2c5c4e9: push   rbx
    0x2c5c4ea: push   rax
    0x2c5c4eb: mov    r14,rdx
    0x2c5c4ee: mov    ebp,esi
    0x2c5c4f0: mov    rbx,rdi
    0x2c5c4f3: mov    rdi,r14
    0x2c5c4f6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5c4fb: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c5c500: mov    r15,rax
    0x2c5c503: add    rbx,0x110
    0x2c5c50a: movsxd rsi,ebp
    0x2c5c50d: mov    rdi,rbx
    0x2c5c510: call   1e3ebd0 <Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5c515: mov    rbp,rax
    0x2c5c518: mov    rdi,rbp
    0x2c5c51b: call   1ed0080 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5c520: mov    rbx,rax
    0x2c5c523: mov    rdi,rbp
    0x2c5c526: call   1e64550 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5c52b: mov    r12,rax
    0x2c5c52e: cmp    rbx,r12
    0x2c5c531: je     2c5c57e
    0x2c5c533: mov    r13,rsp
    0x2c5c536: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5c540: mov    esi,DWORD PTR [rbx]
    0x2c5c542: mov    rdi,r15
    0x2c5c545: call   1f58250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::At(unsigned int) const@plt>
    0x2c5c54a: test   rax,rax
    0x2c5c54d: je     2c5c575
    0x2c5c54f: mov    rdi,rax
    0x2c5c552: call   1e88200 <GameCore::Definition::GreatPersonClass::GetName() const@plt>
    0x2c5c557: mov    rdi,r13
    0x2c5c55a: mov    rsi,rax
    0x2c5c55d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5c562: mov    rdi,r14
    0x2c5c565: mov    rsi,r13
    0x2c5c568: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5c56d: mov    rdi,r13
    0x2c5c570: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5c575: add    rbx,0x4
    0x2c5c579: cmp    r12,rbx
    0x2c5c57c: jne    2c5c540
    0x2c5c57e: add    rsp,0x8
    0x2c5c582: pop    rbx
    0x2c5c583: pop    r12
    0x2c5c585: pop    r13
    0x2c5c587: pop    r14
    0x2c5c589: pop    r15
    0x2c5c58b: pop    rbp
    0x2c5c58c: ret
    0x2c5c58d: mov    rbx,rax
    0x2c5c590: mov    rdi,rsp
    0x2c5c593: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5c598: mov    rdi,rbx
    0x2c5c59b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5c4e0);
}

// XP2 pending 0x2c5c750
void ResolutionGreatPersonClassTarget::GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c5c750: push   r15
    0x2c5c752: push   r14
    0x2c5c754: push   r13
    0x2c5c756: push   r12
    0x2c5c758: push   rbx
    0x2c5c759: mov    r14,rsi
    0x2c5c75c: mov    r12,rdi
    0x2c5c75f: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c5c764: mov    r15,rax
    0x2c5c767: add    r12,0xc
    0x2c5c76b: mov    rdi,r12
    0x2c5c76e: call   1ec9710 <Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>::size() const@plt>
    0x2c5c773: test   eax,eax
    0x2c5c775: je     2c5c7f6
    0x2c5c777: xor    ebx,ebx
    0x2c5c779: nop    DWORD PTR [rax+0x0]
    0x2c5c780: mov    rdi,r12
    0x2c5c783: mov    rsi,rbx
    0x2c5c786: call   1f719a0 <Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5c78b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5c78e: je     2c5c7d0
    0x2c5c790: mov    rdi,r12
    0x2c5c793: mov    rsi,rbx
    0x2c5c796: call   1f719a0 <Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5c79b: mov    esi,DWORD PTR [rax]
    0x2c5c79d: mov    rdi,r15
    0x2c5c7a0: call   1f58250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::At(unsigned int) const@plt>
    0x2c5c7a5: test   rax,rax
    0x2c5c7a8: je     2c5c7d0
    0x2c5c7aa: mov    rdi,rax
    0x2c5c7ad: call   1e88200 <GameCore::Definition::GreatPersonClass::GetName() const@plt>
    0x2c5c7b2: mov    r13,rax
    0x2c5c7b5: mov    rdi,r14
    0x2c5c7b8: mov    rsi,rbx
    0x2c5c7bb: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5c7c0: mov    rdi,rax
    0x2c5c7c3: mov    rsi,r13
    0x2c5c7c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5c7cb: jmp    2c5c7e3
    0x2c5c7cd: nop    DWORD PTR [rax]
    0x2c5c7d0: mov    rdi,r14
    0x2c5c7d3: mov    rsi,rbx
    0x2c5c7d6: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5c7db: mov    rdi,rax
    0x2c5c7de: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5c7e3: add    rbx,0x1
    0x2c5c7e7: mov    rdi,r12
    0x2c5c7ea: call   1ec9710 <Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>::size() const@plt>
    0x2c5c7ef: mov    eax,eax
    0x2c5c7f1: cmp    rbx,rax
    0x2c5c7f4: jb     2c5c780
    0x2c5c7f6: pop    rbx
    0x2c5c7f7: pop    r12
    0x2c5c7f9: pop    r13
    0x2c5c7fb: pop    r14
    0x2c5c7fd: pop    r15
    0x2c5c7ff: ret
    */
    xp2::unimplemented(0x2c5c750);
}

// XP2 pending 0x2c5c870
Serialization::OStream & ResolutionGreatPersonClassTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5c870: push   rbp
    0x2c5c871: push   r14
    0x2c5c873: push   rbx
    0x2c5c874: sub    rsp,0x10
    0x2c5c878: mov    rbx,rsi
    0x2c5c87b: mov    r14,rdi
    0x2c5c87e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5c886: lea    rsi,[rsp+0xc]
    0x2c5c88b: mov    rdi,rbx
    0x2c5c88e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5c893: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5c897: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c5c89c: mov    rdi,rbx
    0x2c5c89f: mov    esi,ebp
    0x2c5c8a1: mov    rdx,rax
    0x2c5c8a4: call   1f4ff40 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x2c5c8a9: lea    rsi,[r14+0x110]
    0x2c5c8b0: mov    rdi,rbx
    0x2c5c8b3: call   1f5bbe0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5c8b8: lea    rsi,[r14+0xc]
    0x2c5c8bc: mov    rdi,rbx
    0x2c5c8bf: call   1eeb930 <Serialization::OStream& Serialization::operator<< <GameCore::GreatPersonClassTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul> const&)@plt>
    0x2c5c8c4: mov    rax,rbx
    0x2c5c8c7: add    rsp,0x10
    0x2c5c8cb: pop    rbx
    0x2c5c8cc: pop    r14
    0x2c5c8ce: pop    rbp
    0x2c5c8cf: ret
    */
    xp2::unimplemented(0x2c5c870);
}

// XP2 pending 0x2c5c8d0
Serialization::IStream & ResolutionGreatPersonClassTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5c8d0: push   r14
    0x2c5c8d2: push   rbx
    0x2c5c8d3: sub    rsp,0x18
    0x2c5c8d7: mov    r14,rsi
    0x2c5c8da: mov    rbx,rdi
    0x2c5c8dd: lea    rsi,[rsp+0xc]
    0x2c5c8e2: mov    rdi,r14
    0x2c5c8e5: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5c8ea: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c5c8ef: mov    rdi,r14
    0x2c5c8f2: mov    rsi,rax
    0x2c5c8f5: call   1f551e0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x2c5c8fa: mov    DWORD PTR [rbx+0x8],eax
    0x2c5c8fd: lea    rsi,[rbx+0x110]
    0x2c5c904: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5c908: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5c910: lea    rcx,[rsp+0x14]
    0x2c5c915: mov    rdi,r14
    0x2c5c918: mov    r8,rsi
    0x2c5c91b: call   1e0de60 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5c920: add    rbx,0xc
    0x2c5c924: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5c928: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5c930: lea    rcx,[rsp+0x10]
    0x2c5c935: mov    rdi,r14
    0x2c5c938: mov    rsi,rbx
    0x2c5c93b: mov    r8,rbx
    0x2c5c93e: call   1ec6ed0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>, Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>&)@plt>
    0x2c5c943: mov    rax,r14
    0x2c5c946: add    rsp,0x18
    0x2c5c94a: pop    rbx
    0x2c5c94b: pop    r14
    0x2c5c94d: ret
    */
    xp2::unimplemented(0x2c5c8d0);
}

// XP2 pending 0x2c5f4a0
ResolutionGreatPersonClassTarget::ResolutionGreatPersonClassTarget() {
    /* XP2 assembly
    0x2c5f4a0: push   rbx
    0x2c5f4a1: mov    rbx,rdi
    0x2c5f4a4: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f4a9: mov    rax,QWORD PTR [rip+0xea6ea0]        # 3b06350 <vtable for GameCore::Congress::ResolutionGreatPersonClassTarget+0x1d828>
    0x2c5f4b0: add    rax,0x10
    0x2c5f4b4: mov    QWORD PTR [rbx],rax
    0x2c5f4b7: add    rbx,0x110
    0x2c5f4be: mov    rdi,rbx
    0x2c5f4c1: pop    rbx
    0x2c5f4c2: jmp    1e76f60 <Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    xp2::unimplemented(0x2c5f4a0);
}

// XP2 pending 0x2c635a0
ResolutionGreatPersonClassTarget::~ResolutionGreatPersonClassTarget() {
    /* XP2 assembly
    0x2c635a0: mov    rax,QWORD PTR [rip+0xea2da9]        # 3b06350 <vtable for GameCore::Congress::ResolutionGreatPersonClassTarget+0x1d828>
    0x2c635a7: add    rax,0x10
    0x2c635ab: mov    QWORD PTR [rdi],rax
    0x2c635ae: add    rdi,0x110
    0x2c635b5: jmp    1e1c680 <Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x2c635a0);
}

} // namespace xp2::GameCore::Congress
