#include "xp2/GameCore/Congress/ResolutionPolicyTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c5a700
String::Basic ResolutionPolicyTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5a700: push   r14
    0x2c5a702: push   rbx
    0x2c5a703: push   rax
    0x2c5a704: mov    rbx,rsi
    0x2c5a707: mov    r14,rdi
    0x2c5a70a: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c5a70f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5a712: mov    rdi,rax
    0x2c5a715: call   1eec9c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::Find(unsigned int) const@plt>
    0x2c5a71a: test   rax,rax
    0x2c5a71d: je     2c5a734
    0x2c5a71f: mov    rdi,rax
    0x2c5a722: call   1fa6dc0 <GameCore::Definition::Policy::GetName() const@plt>
    0x2c5a727: mov    rdi,r14
    0x2c5a72a: mov    rsi,rax
    0x2c5a72d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5a732: jmp    2c5a73c
    0x2c5a734: mov    rdi,r14
    0x2c5a737: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5a73c: mov    rax,r14
    0x2c5a73f: add    rsp,0x8
    0x2c5a743: pop    rbx
    0x2c5a744: pop    r14
    0x2c5a746: ret
    */
    xp2::unimplemented(0x2c5a700);
}

// XP2 pending 0x2c5a860
void ResolutionPolicyTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5a860: push   rbp
    0x2c5a861: push   r15
    0x2c5a863: push   r14
    0x2c5a865: push   r13
    0x2c5a867: push   r12
    0x2c5a869: push   rbx
    0x2c5a86a: push   rax
    0x2c5a86b: mov    r14,rdx
    0x2c5a86e: mov    ebp,esi
    0x2c5a870: mov    rbx,rdi
    0x2c5a873: mov    rdi,r14
    0x2c5a876: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5a87b: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c5a880: mov    r15,rax
    0x2c5a883: add    rbx,0x110
    0x2c5a88a: movsxd rsi,ebp
    0x2c5a88d: mov    rdi,rbx
    0x2c5a890: call   1e89d90 <Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5a895: mov    rbp,rax
    0x2c5a898: mov    rdi,rbp
    0x2c5a89b: call   1e057b0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5a8a0: mov    rbx,rax
    0x2c5a8a3: mov    rdi,rbp
    0x2c5a8a6: call   1ea2830 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5a8ab: mov    r12,rax
    0x2c5a8ae: cmp    rbx,r12
    0x2c5a8b1: je     2c5a8fe
    0x2c5a8b3: mov    r13,rsp
    0x2c5a8b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5a8c0: mov    esi,DWORD PTR [rbx]
    0x2c5a8c2: mov    rdi,r15
    0x2c5a8c5: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x2c5a8ca: test   rax,rax
    0x2c5a8cd: je     2c5a8f5
    0x2c5a8cf: mov    rdi,rax
    0x2c5a8d2: call   1ed1190 <GameCore::Definition::Policy::GetPolicyType() const@plt>
    0x2c5a8d7: mov    rdi,r13
    0x2c5a8da: mov    rsi,rax
    0x2c5a8dd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5a8e2: mov    rdi,r14
    0x2c5a8e5: mov    rsi,r13
    0x2c5a8e8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5a8ed: mov    rdi,r13
    0x2c5a8f0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5a8f5: add    rbx,0x4
    0x2c5a8f9: cmp    r12,rbx
    0x2c5a8fc: jne    2c5a8c0
    0x2c5a8fe: add    rsp,0x8
    0x2c5a902: pop    rbx
    0x2c5a903: pop    r12
    0x2c5a905: pop    r13
    0x2c5a907: pop    r14
    0x2c5a909: pop    r15
    0x2c5a90b: pop    rbp
    0x2c5a90c: ret
    0x2c5a90d: mov    rbx,rax
    0x2c5a910: mov    rdi,rsp
    0x2c5a913: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5a918: mov    rdi,rbx
    0x2c5a91b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5a860);
}

// XP2 pending 0x2c5a920
void ResolutionPolicyTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5a920: push   rbp
    0x2c5a921: push   r15
    0x2c5a923: push   r14
    0x2c5a925: push   r13
    0x2c5a927: push   r12
    0x2c5a929: push   rbx
    0x2c5a92a: push   rax
    0x2c5a92b: mov    r14,rdx
    0x2c5a92e: mov    ebp,esi
    0x2c5a930: mov    rbx,rdi
    0x2c5a933: mov    rdi,r14
    0x2c5a936: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5a93b: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c5a940: mov    r15,rax
    0x2c5a943: add    rbx,0x110
    0x2c5a94a: movsxd rsi,ebp
    0x2c5a94d: mov    rdi,rbx
    0x2c5a950: call   1e89d90 <Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5a955: mov    rbp,rax
    0x2c5a958: mov    rdi,rbp
    0x2c5a95b: call   1e057b0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5a960: mov    rbx,rax
    0x2c5a963: mov    rdi,rbp
    0x2c5a966: call   1ea2830 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5a96b: mov    r12,rax
    0x2c5a96e: cmp    rbx,r12
    0x2c5a971: je     2c5a9be
    0x2c5a973: mov    r13,rsp
    0x2c5a976: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5a980: mov    esi,DWORD PTR [rbx]
    0x2c5a982: mov    rdi,r15
    0x2c5a985: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x2c5a98a: test   rax,rax
    0x2c5a98d: je     2c5a9b5
    0x2c5a98f: mov    rdi,rax
    0x2c5a992: call   1fa6dc0 <GameCore::Definition::Policy::GetName() const@plt>
    0x2c5a997: mov    rdi,r13
    0x2c5a99a: mov    rsi,rax
    0x2c5a99d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5a9a2: mov    rdi,r14
    0x2c5a9a5: mov    rsi,r13
    0x2c5a9a8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5a9ad: mov    rdi,r13
    0x2c5a9b0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5a9b5: add    rbx,0x4
    0x2c5a9b9: cmp    r12,rbx
    0x2c5a9bc: jne    2c5a980
    0x2c5a9be: add    rsp,0x8
    0x2c5a9c2: pop    rbx
    0x2c5a9c3: pop    r12
    0x2c5a9c5: pop    r13
    0x2c5a9c7: pop    r14
    0x2c5a9c9: pop    r15
    0x2c5a9cb: pop    rbp
    0x2c5a9cc: ret
    0x2c5a9cd: mov    rbx,rax
    0x2c5a9d0: mov    rdi,rsp
    0x2c5a9d3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5a9d8: mov    rdi,rbx
    0x2c5a9db: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5a920);
}

// XP2 pending 0x2c5ab90
void ResolutionPolicyTarget::GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c5ab90: push   r15
    0x2c5ab92: push   r14
    0x2c5ab94: push   r13
    0x2c5ab96: push   r12
    0x2c5ab98: push   rbx
    0x2c5ab99: mov    r14,rsi
    0x2c5ab9c: mov    r12,rdi
    0x2c5ab9f: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c5aba4: mov    r15,rax
    0x2c5aba7: add    r12,0xc
    0x2c5abab: mov    rdi,r12
    0x2c5abae: call   1edb120 <Types::StaticArray<GameCore::PolicyTypes, 64ul>::size() const@plt>
    0x2c5abb3: test   eax,eax
    0x2c5abb5: je     2c5ac36
    0x2c5abb7: xor    ebx,ebx
    0x2c5abb9: nop    DWORD PTR [rax+0x0]
    0x2c5abc0: mov    rdi,r12
    0x2c5abc3: mov    rsi,rbx
    0x2c5abc6: call   1f5eef0 <Types::StaticArray<GameCore::PolicyTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5abcb: cmp    DWORD PTR [rax],0xffffffff
    0x2c5abce: je     2c5ac10
    0x2c5abd0: mov    rdi,r12
    0x2c5abd3: mov    rsi,rbx
    0x2c5abd6: call   1f5eef0 <Types::StaticArray<GameCore::PolicyTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5abdb: mov    esi,DWORD PTR [rax]
    0x2c5abdd: mov    rdi,r15
    0x2c5abe0: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x2c5abe5: test   rax,rax
    0x2c5abe8: je     2c5ac10
    0x2c5abea: mov    rdi,rax
    0x2c5abed: call   1fa6dc0 <GameCore::Definition::Policy::GetName() const@plt>
    0x2c5abf2: mov    r13,rax
    0x2c5abf5: mov    rdi,r14
    0x2c5abf8: mov    rsi,rbx
    0x2c5abfb: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5ac00: mov    rdi,rax
    0x2c5ac03: mov    rsi,r13
    0x2c5ac06: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5ac0b: jmp    2c5ac23
    0x2c5ac0d: nop    DWORD PTR [rax]
    0x2c5ac10: mov    rdi,r14
    0x2c5ac13: mov    rsi,rbx
    0x2c5ac16: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5ac1b: mov    rdi,rax
    0x2c5ac1e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5ac23: add    rbx,0x1
    0x2c5ac27: mov    rdi,r12
    0x2c5ac2a: call   1edb120 <Types::StaticArray<GameCore::PolicyTypes, 64ul>::size() const@plt>
    0x2c5ac2f: mov    eax,eax
    0x2c5ac31: cmp    rbx,rax
    0x2c5ac34: jb     2c5abc0
    0x2c5ac36: pop    rbx
    0x2c5ac37: pop    r12
    0x2c5ac39: pop    r13
    0x2c5ac3b: pop    r14
    0x2c5ac3d: pop    r15
    0x2c5ac3f: ret
    */
    xp2::unimplemented(0x2c5ab90);
}

// XP2 pending 0x2c5acb0
Serialization::OStream & ResolutionPolicyTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5acb0: push   rbp
    0x2c5acb1: push   r14
    0x2c5acb3: push   rbx
    0x2c5acb4: sub    rsp,0x10
    0x2c5acb8: mov    rbx,rsi
    0x2c5acbb: mov    r14,rdi
    0x2c5acbe: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5acc6: lea    rsi,[rsp+0xc]
    0x2c5accb: mov    rdi,rbx
    0x2c5acce: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5acd3: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5acd7: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c5acdc: mov    rdi,rbx
    0x2c5acdf: mov    esi,ebp
    0x2c5ace1: mov    rdx,rax
    0x2c5ace4: call   1e4f110 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&)@plt>
    0x2c5ace9: lea    rsi,[r14+0x110]
    0x2c5acf0: mov    rdi,rbx
    0x2c5acf3: call   1f26d70 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5acf8: lea    rsi,[r14+0xc]
    0x2c5acfc: mov    rdi,rbx
    0x2c5acff: call   1f344a0 <Serialization::OStream& Serialization::operator<< <GameCore::PolicyTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::PolicyTypes, 64ul> const&)@plt>
    0x2c5ad04: mov    rax,rbx
    0x2c5ad07: add    rsp,0x10
    0x2c5ad0b: pop    rbx
    0x2c5ad0c: pop    r14
    0x2c5ad0e: pop    rbp
    0x2c5ad0f: ret
    */
    xp2::unimplemented(0x2c5acb0);
}

// XP2 pending 0x2c5ad10
Serialization::IStream & ResolutionPolicyTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5ad10: push   r14
    0x2c5ad12: push   rbx
    0x2c5ad13: sub    rsp,0x18
    0x2c5ad17: mov    r14,rsi
    0x2c5ad1a: mov    rbx,rdi
    0x2c5ad1d: lea    rsi,[rsp+0xc]
    0x2c5ad22: mov    rdi,r14
    0x2c5ad25: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5ad2a: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c5ad2f: mov    rdi,r14
    0x2c5ad32: mov    rsi,rax
    0x2c5ad35: call   1f42c00 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&)@plt>
    0x2c5ad3a: mov    DWORD PTR [rbx+0x8],eax
    0x2c5ad3d: lea    rsi,[rbx+0x110]
    0x2c5ad44: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5ad48: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5ad50: lea    rcx,[rsp+0x14]
    0x2c5ad55: mov    rdi,r14
    0x2c5ad58: mov    r8,rsi
    0x2c5ad5b: call   1e32650 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5ad60: add    rbx,0xc
    0x2c5ad64: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5ad68: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5ad70: lea    rcx,[rsp+0x10]
    0x2c5ad75: mov    rdi,r14
    0x2c5ad78: mov    rsi,rbx
    0x2c5ad7b: mov    r8,rbx
    0x2c5ad7e: call   1f6a9c0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::PolicyTypes, 64ul>, Types::StaticArray<GameCore::PolicyTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::PolicyTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::PolicyTypes, 64ul>&)@plt>
    0x2c5ad83: mov    rax,r14
    0x2c5ad86: add    rsp,0x18
    0x2c5ad8a: pop    rbx
    0x2c5ad8b: pop    r14
    0x2c5ad8d: ret
    */
    xp2::unimplemented(0x2c5ad10);
}

// XP2 pending 0x2c5f3e0
ResolutionPolicyTarget::ResolutionPolicyTarget() {
    /* XP2 assembly
    0x2c5f3e0: push   rbx
    0x2c5f3e1: mov    rbx,rdi
    0x2c5f3e4: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f3e9: mov    rax,QWORD PTR [rip+0xeb47a0]        # 3b13b90 <vtable for GameCore::Congress::ResolutionPolicyTarget+0x2b6e8>
    0x2c5f3f0: add    rax,0x10
    0x2c5f3f4: mov    QWORD PTR [rbx],rax
    0x2c5f3f7: add    rbx,0x110
    0x2c5f3fe: mov    rdi,rbx
    0x2c5f401: pop    rbx
    0x2c5f402: jmp    1eac0f0 <Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    xp2::unimplemented(0x2c5f3e0);
}

// XP2 pending 0x2c630a0
ResolutionPolicyTarget::~ResolutionPolicyTarget() {
    /* XP2 assembly
    0x2c630a0: mov    rax,QWORD PTR [rip+0xeb0ae9]        # 3b13b90 <vtable for GameCore::Congress::ResolutionPolicyTarget+0x2b6e8>
    0x2c630a7: add    rax,0x10
    0x2c630ab: mov    QWORD PTR [rdi],rax
    0x2c630ae: add    rdi,0x110
    0x2c630b5: jmp    1e8b690 <Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x2c630a0);
}

} // namespace xp2::GameCore::Congress
