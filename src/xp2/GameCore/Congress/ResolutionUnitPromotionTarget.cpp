#include "xp2/GameCore/Congress/ResolutionUnitPromotionTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c59920
String::Basic ResolutionUnitPromotionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c59920: push   r14
    0x2c59922: push   rbx
    0x2c59923: push   rax
    0x2c59924: mov    rbx,rsi
    0x2c59927: mov    r14,rdi
    0x2c5992a: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x2c5992f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c59932: mov    rdi,rax
    0x2c59935: call   1e8bd50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::Find(unsigned int) const@plt>
    0x2c5993a: test   rax,rax
    0x2c5993d: je     2c59954
    0x2c5993f: mov    rdi,rax
    0x2c59942: call   1e31a60 <GameCore::Definition::UnitPromotionClass::GetName() const@plt>
    0x2c59947: mov    rdi,r14
    0x2c5994a: mov    rsi,rax
    0x2c5994d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c59952: jmp    2c5995c
    0x2c59954: mov    rdi,r14
    0x2c59957: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5995c: mov    rax,r14
    0x2c5995f: add    rsp,0x8
    0x2c59963: pop    rbx
    0x2c59964: pop    r14
    0x2c59966: ret
    */
    xp2::unimplemented(0x2c59920);
}

// XP2 pending 0x2c59a80
void ResolutionUnitPromotionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c59a80: push   rbp
    0x2c59a81: push   r15
    0x2c59a83: push   r14
    0x2c59a85: push   r13
    0x2c59a87: push   r12
    0x2c59a89: push   rbx
    0x2c59a8a: push   rax
    0x2c59a8b: mov    r14,rdx
    0x2c59a8e: mov    ebp,esi
    0x2c59a90: mov    rbx,rdi
    0x2c59a93: mov    rdi,r14
    0x2c59a96: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c59a9b: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x2c59aa0: mov    r15,rax
    0x2c59aa3: add    rbx,0x110
    0x2c59aaa: movsxd rsi,ebp
    0x2c59aad: mov    rdi,rbx
    0x2c59ab0: call   1ede850 <Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c59ab5: mov    rbp,rax
    0x2c59ab8: mov    rdi,rbp
    0x2c59abb: call   1eb73f0 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c59ac0: mov    rbx,rax
    0x2c59ac3: mov    rdi,rbp
    0x2c59ac6: call   1f62c00 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c59acb: mov    r12,rax
    0x2c59ace: cmp    rbx,r12
    0x2c59ad1: je     2c59b1e
    0x2c59ad3: mov    r13,rsp
    0x2c59ad6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c59ae0: mov    esi,DWORD PTR [rbx]
    0x2c59ae2: mov    rdi,r15
    0x2c59ae5: call   1f9a5d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::At(unsigned int) const@plt>
    0x2c59aea: test   rax,rax
    0x2c59aed: je     2c59b15
    0x2c59aef: mov    rdi,rax
    0x2c59af2: call   1ee9140 <GameCore::Definition::UnitPromotionClass::GetPromotionClassType() const@plt>
    0x2c59af7: mov    rdi,r13
    0x2c59afa: mov    rsi,rax
    0x2c59afd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c59b02: mov    rdi,r14
    0x2c59b05: mov    rsi,r13
    0x2c59b08: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c59b0d: mov    rdi,r13
    0x2c59b10: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c59b15: add    rbx,0x4
    0x2c59b19: cmp    r12,rbx
    0x2c59b1c: jne    2c59ae0
    0x2c59b1e: add    rsp,0x8
    0x2c59b22: pop    rbx
    0x2c59b23: pop    r12
    0x2c59b25: pop    r13
    0x2c59b27: pop    r14
    0x2c59b29: pop    r15
    0x2c59b2b: pop    rbp
    0x2c59b2c: ret
    0x2c59b2d: mov    rbx,rax
    0x2c59b30: mov    rdi,rsp
    0x2c59b33: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c59b38: mov    rdi,rbx
    0x2c59b3b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c59a80);
}

// XP2 pending 0x2c59b40
void ResolutionUnitPromotionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c59b40: push   rbp
    0x2c59b41: push   r15
    0x2c59b43: push   r14
    0x2c59b45: push   r13
    0x2c59b47: push   r12
    0x2c59b49: push   rbx
    0x2c59b4a: push   rax
    0x2c59b4b: mov    r14,rdx
    0x2c59b4e: mov    ebp,esi
    0x2c59b50: mov    rbx,rdi
    0x2c59b53: mov    rdi,r14
    0x2c59b56: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c59b5b: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x2c59b60: mov    r15,rax
    0x2c59b63: add    rbx,0x110
    0x2c59b6a: movsxd rsi,ebp
    0x2c59b6d: mov    rdi,rbx
    0x2c59b70: call   1ede850 <Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c59b75: mov    rbp,rax
    0x2c59b78: mov    rdi,rbp
    0x2c59b7b: call   1eb73f0 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c59b80: mov    rbx,rax
    0x2c59b83: mov    rdi,rbp
    0x2c59b86: call   1f62c00 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c59b8b: mov    r12,rax
    0x2c59b8e: cmp    rbx,r12
    0x2c59b91: je     2c59bde
    0x2c59b93: mov    r13,rsp
    0x2c59b96: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c59ba0: mov    esi,DWORD PTR [rbx]
    0x2c59ba2: mov    rdi,r15
    0x2c59ba5: call   1f9a5d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::At(unsigned int) const@plt>
    0x2c59baa: test   rax,rax
    0x2c59bad: je     2c59bd5
    0x2c59baf: mov    rdi,rax
    0x2c59bb2: call   1e31a60 <GameCore::Definition::UnitPromotionClass::GetName() const@plt>
    0x2c59bb7: mov    rdi,r13
    0x2c59bba: mov    rsi,rax
    0x2c59bbd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c59bc2: mov    rdi,r14
    0x2c59bc5: mov    rsi,r13
    0x2c59bc8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c59bcd: mov    rdi,r13
    0x2c59bd0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c59bd5: add    rbx,0x4
    0x2c59bd9: cmp    r12,rbx
    0x2c59bdc: jne    2c59ba0
    0x2c59bde: add    rsp,0x8
    0x2c59be2: pop    rbx
    0x2c59be3: pop    r12
    0x2c59be5: pop    r13
    0x2c59be7: pop    r14
    0x2c59be9: pop    r15
    0x2c59beb: pop    rbp
    0x2c59bec: ret
    0x2c59bed: mov    rbx,rax
    0x2c59bf0: mov    rdi,rsp
    0x2c59bf3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c59bf8: mov    rdi,rbx
    0x2c59bfb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c59b40);
}

// XP2 pending 0x2c59db0
void ResolutionUnitPromotionTarget::GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c59db0: push   r15
    0x2c59db2: push   r14
    0x2c59db4: push   r13
    0x2c59db6: push   r12
    0x2c59db8: push   rbx
    0x2c59db9: mov    r14,rsi
    0x2c59dbc: mov    r12,rdi
    0x2c59dbf: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x2c59dc4: mov    r15,rax
    0x2c59dc7: add    r12,0xc
    0x2c59dcb: mov    rdi,r12
    0x2c59dce: call   1ea4b50 <Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>::size() const@plt>
    0x2c59dd3: test   eax,eax
    0x2c59dd5: je     2c59e56
    0x2c59dd7: xor    ebx,ebx
    0x2c59dd9: nop    DWORD PTR [rax+0x0]
    0x2c59de0: mov    rdi,r12
    0x2c59de3: mov    rsi,rbx
    0x2c59de6: call   1e3a7a0 <Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c59deb: cmp    DWORD PTR [rax],0xffffffff
    0x2c59dee: je     2c59e30
    0x2c59df0: mov    rdi,r12
    0x2c59df3: mov    rsi,rbx
    0x2c59df6: call   1e3a7a0 <Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c59dfb: mov    esi,DWORD PTR [rax]
    0x2c59dfd: mov    rdi,r15
    0x2c59e00: call   1f9a5d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::At(unsigned int) const@plt>
    0x2c59e05: test   rax,rax
    0x2c59e08: je     2c59e30
    0x2c59e0a: mov    rdi,rax
    0x2c59e0d: call   1e31a60 <GameCore::Definition::UnitPromotionClass::GetName() const@plt>
    0x2c59e12: mov    r13,rax
    0x2c59e15: mov    rdi,r14
    0x2c59e18: mov    rsi,rbx
    0x2c59e1b: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c59e20: mov    rdi,rax
    0x2c59e23: mov    rsi,r13
    0x2c59e26: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c59e2b: jmp    2c59e43
    0x2c59e2d: nop    DWORD PTR [rax]
    0x2c59e30: mov    rdi,r14
    0x2c59e33: mov    rsi,rbx
    0x2c59e36: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c59e3b: mov    rdi,rax
    0x2c59e3e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c59e43: add    rbx,0x1
    0x2c59e47: mov    rdi,r12
    0x2c59e4a: call   1ea4b50 <Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>::size() const@plt>
    0x2c59e4f: mov    eax,eax
    0x2c59e51: cmp    rbx,rax
    0x2c59e54: jb     2c59de0
    0x2c59e56: pop    rbx
    0x2c59e57: pop    r12
    0x2c59e59: pop    r13
    0x2c59e5b: pop    r14
    0x2c59e5d: pop    r15
    0x2c59e5f: ret
    */
    xp2::unimplemented(0x2c59db0);
}

// XP2 pending 0x2c59ed0
Serialization::OStream & ResolutionUnitPromotionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c59ed0: push   rbp
    0x2c59ed1: push   r14
    0x2c59ed3: push   rbx
    0x2c59ed4: sub    rsp,0x10
    0x2c59ed8: mov    rbx,rsi
    0x2c59edb: mov    r14,rdi
    0x2c59ede: mov    DWORD PTR [rsp+0xc],0x3
    0x2c59ee6: lea    rsi,[rsp+0xc]
    0x2c59eeb: mov    rdi,rbx
    0x2c59eee: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c59ef3: mov    ebp,DWORD PTR [r14+0x8]
    0x2c59ef7: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x2c59efc: mov    rdi,rbx
    0x2c59eff: mov    esi,ebp
    0x2c59f01: mov    rdx,rax
    0x2c59f04: call   1eb01c0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&)@plt>
    0x2c59f09: lea    rsi,[r14+0x110]
    0x2c59f10: mov    rdi,rbx
    0x2c59f13: call   1fb47d0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c59f18: lea    rsi,[r14+0xc]
    0x2c59f1c: mov    rdi,rbx
    0x2c59f1f: call   1e397b0 <Serialization::OStream& Serialization::operator<< <GameCore::UnitPromotionClassTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul> const&)@plt>
    0x2c59f24: mov    rax,rbx
    0x2c59f27: add    rsp,0x10
    0x2c59f2b: pop    rbx
    0x2c59f2c: pop    r14
    0x2c59f2e: pop    rbp
    0x2c59f2f: ret
    */
    xp2::unimplemented(0x2c59ed0);
}

// XP2 pending 0x2c59f30
Serialization::IStream & ResolutionUnitPromotionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c59f30: push   r14
    0x2c59f32: push   rbx
    0x2c59f33: sub    rsp,0x18
    0x2c59f37: mov    r14,rsi
    0x2c59f3a: mov    rbx,rdi
    0x2c59f3d: lea    rsi,[rsp+0xc]
    0x2c59f42: mov    rdi,r14
    0x2c59f45: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c59f4a: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x2c59f4f: mov    rdi,r14
    0x2c59f52: mov    rsi,rax
    0x2c59f55: call   1f13670 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&)@plt>
    0x2c59f5a: mov    DWORD PTR [rbx+0x8],eax
    0x2c59f5d: lea    rsi,[rbx+0x110]
    0x2c59f64: mov    edx,DWORD PTR [rsp+0xc]
    0x2c59f68: mov    DWORD PTR [rsp+0x14],0x2
    0x2c59f70: lea    rcx,[rsp+0x14]
    0x2c59f75: mov    rdi,r14
    0x2c59f78: mov    r8,rsi
    0x2c59f7b: call   1f6b2d0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c59f80: add    rbx,0xc
    0x2c59f84: mov    edx,DWORD PTR [rsp+0xc]
    0x2c59f88: mov    DWORD PTR [rsp+0x10],0x3
    0x2c59f90: lea    rcx,[rsp+0x10]
    0x2c59f95: mov    rdi,r14
    0x2c59f98: mov    rsi,rbx
    0x2c59f9b: mov    r8,rbx
    0x2c59f9e: call   1efa890 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>, Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>&)@plt>
    0x2c59fa3: mov    rax,r14
    0x2c59fa6: add    rsp,0x18
    0x2c59faa: pop    rbx
    0x2c59fab: pop    r14
    0x2c59fad: ret
    */
    xp2::unimplemented(0x2c59f30);
}

// XP2 pending 0x2c5f380
ResolutionUnitPromotionTarget::ResolutionUnitPromotionTarget() {
    /* XP2 assembly
    0x2c5f380: push   rbx
    0x2c5f381: mov    rbx,rdi
    0x2c5f384: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f389: mov    rax,QWORD PTR [rip+0xeae920]        # 3b0dcb0 <vtable for GameCore::Congress::ResolutionUnitPromotionTarget+0x25b48>
    0x2c5f390: add    rax,0x10
    0x2c5f394: mov    QWORD PTR [rbx],rax
    0x2c5f397: add    rbx,0x110
    0x2c5f39e: mov    rdi,rbx
    0x2c5f3a1: pop    rbx
    0x2c5f3a2: jmp    1ef5a20 <Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    xp2::unimplemented(0x2c5f380);
}

// XP2 pending 0x2c62e20
ResolutionUnitPromotionTarget::~ResolutionUnitPromotionTarget() {
    /* XP2 assembly
    0x2c62e20: mov    rax,QWORD PTR [rip+0xeaae89]        # 3b0dcb0 <vtable for GameCore::Congress::ResolutionUnitPromotionTarget+0x25b48>
    0x2c62e27: add    rax,0x10
    0x2c62e2b: mov    QWORD PTR [rdi],rax
    0x2c62e2e: add    rdi,0x110
    0x2c62e35: jmp    1f7dbd0 <Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x2c62e20);
}

} // namespace xp2::GameCore::Congress
