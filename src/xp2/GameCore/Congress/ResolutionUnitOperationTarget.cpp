#include "xp2/GameCore/Congress/ResolutionUnitOperationTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c5ec60
String::Basic ResolutionUnitOperationTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5ec60: push   r14
    0x2c5ec62: push   rbx
    0x2c5ec63: push   rax
    0x2c5ec64: mov    rbx,rsi
    0x2c5ec67: mov    r14,rdi
    0x2c5ec6a: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2c5ec6f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5ec72: mov    rdi,rax
    0x2c5ec75: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2c5ec7a: test   rax,rax
    0x2c5ec7d: je     2c5ec94
    0x2c5ec7f: mov    rdi,rax
    0x2c5ec82: call   1ee2310 <GameCore::Definition::UnitOperation::GetDescription() const@plt>
    0x2c5ec87: mov    rdi,r14
    0x2c5ec8a: mov    rsi,rax
    0x2c5ec8d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5ec92: jmp    2c5ec9c
    0x2c5ec94: mov    rdi,r14
    0x2c5ec97: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5ec9c: mov    rax,r14
    0x2c5ec9f: add    rsp,0x8
    0x2c5eca3: pop    rbx
    0x2c5eca4: pop    r14
    0x2c5eca6: ret
    */
    xp2::unimplemented(0x2c5ec60);
}

// XP2 pending 0x2c5edc0
void ResolutionUnitOperationTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5edc0: push   rbp
    0x2c5edc1: push   r15
    0x2c5edc3: push   r14
    0x2c5edc5: push   r13
    0x2c5edc7: push   r12
    0x2c5edc9: push   rbx
    0x2c5edca: push   rax
    0x2c5edcb: mov    r14,rdx
    0x2c5edce: mov    ebp,esi
    0x2c5edd0: mov    rbx,rdi
    0x2c5edd3: mov    rdi,r14
    0x2c5edd6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5eddb: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2c5ede0: mov    r15,rax
    0x2c5ede3: add    rbx,0x110
    0x2c5edea: movsxd rsi,ebp
    0x2c5eded: mov    rdi,rbx
    0x2c5edf0: call   1eb49f0 <Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5edf5: mov    rbp,rax
    0x2c5edf8: mov    rdi,rbp
    0x2c5edfb: call   1efe060 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5ee00: mov    rbx,rax
    0x2c5ee03: mov    rdi,rbp
    0x2c5ee06: call   1e71660 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5ee0b: mov    r12,rax
    0x2c5ee0e: cmp    rbx,r12
    0x2c5ee11: je     2c5ee5e
    0x2c5ee13: mov    r13,rsp
    0x2c5ee16: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5ee20: mov    esi,DWORD PTR [rbx]
    0x2c5ee22: mov    rdi,r15
    0x2c5ee25: call   1fadec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::At(unsigned int) const@plt>
    0x2c5ee2a: test   rax,rax
    0x2c5ee2d: je     2c5ee55
    0x2c5ee2f: mov    rdi,rax
    0x2c5ee32: call   1e8c290 <GameCore::Definition::UnitOperation::GetOperationType() const@plt>
    0x2c5ee37: mov    rdi,r13
    0x2c5ee3a: mov    rsi,rax
    0x2c5ee3d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5ee42: mov    rdi,r14
    0x2c5ee45: mov    rsi,r13
    0x2c5ee48: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5ee4d: mov    rdi,r13
    0x2c5ee50: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5ee55: add    rbx,0x4
    0x2c5ee59: cmp    r12,rbx
    0x2c5ee5c: jne    2c5ee20
    0x2c5ee5e: add    rsp,0x8
    0x2c5ee62: pop    rbx
    0x2c5ee63: pop    r12
    0x2c5ee65: pop    r13
    0x2c5ee67: pop    r14
    0x2c5ee69: pop    r15
    0x2c5ee6b: pop    rbp
    0x2c5ee6c: ret
    0x2c5ee6d: mov    rbx,rax
    0x2c5ee70: mov    rdi,rsp
    0x2c5ee73: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5ee78: mov    rdi,rbx
    0x2c5ee7b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5edc0);
}

// XP2 pending 0x2c5ee80
void ResolutionUnitOperationTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5ee80: push   rbp
    0x2c5ee81: push   r15
    0x2c5ee83: push   r14
    0x2c5ee85: push   r13
    0x2c5ee87: push   r12
    0x2c5ee89: push   rbx
    0x2c5ee8a: push   rax
    0x2c5ee8b: mov    r14,rdx
    0x2c5ee8e: mov    ebp,esi
    0x2c5ee90: mov    rbx,rdi
    0x2c5ee93: mov    rdi,r14
    0x2c5ee96: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5ee9b: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2c5eea0: mov    r15,rax
    0x2c5eea3: add    rbx,0x110
    0x2c5eeaa: movsxd rsi,ebp
    0x2c5eead: mov    rdi,rbx
    0x2c5eeb0: call   1eb49f0 <Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5eeb5: mov    rbp,rax
    0x2c5eeb8: mov    rdi,rbp
    0x2c5eebb: call   1efe060 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5eec0: mov    rbx,rax
    0x2c5eec3: mov    rdi,rbp
    0x2c5eec6: call   1e71660 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5eecb: mov    r12,rax
    0x2c5eece: cmp    rbx,r12
    0x2c5eed1: je     2c5ef1e
    0x2c5eed3: mov    r13,rsp
    0x2c5eed6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5eee0: mov    esi,DWORD PTR [rbx]
    0x2c5eee2: mov    rdi,r15
    0x2c5eee5: call   1fadec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::At(unsigned int) const@plt>
    0x2c5eeea: test   rax,rax
    0x2c5eeed: je     2c5ef15
    0x2c5eeef: mov    rdi,rax
    0x2c5eef2: call   1ee2310 <GameCore::Definition::UnitOperation::GetDescription() const@plt>
    0x2c5eef7: mov    rdi,r13
    0x2c5eefa: mov    rsi,rax
    0x2c5eefd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5ef02: mov    rdi,r14
    0x2c5ef05: mov    rsi,r13
    0x2c5ef08: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5ef0d: mov    rdi,r13
    0x2c5ef10: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5ef15: add    rbx,0x4
    0x2c5ef19: cmp    r12,rbx
    0x2c5ef1c: jne    2c5eee0
    0x2c5ef1e: add    rsp,0x8
    0x2c5ef22: pop    rbx
    0x2c5ef23: pop    r12
    0x2c5ef25: pop    r13
    0x2c5ef27: pop    r14
    0x2c5ef29: pop    r15
    0x2c5ef2b: pop    rbp
    0x2c5ef2c: ret
    0x2c5ef2d: mov    rbx,rax
    0x2c5ef30: mov    rdi,rsp
    0x2c5ef33: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5ef38: mov    rdi,rbx
    0x2c5ef3b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5ee80);
}

// XP2 pending 0x2c5f0f0
void ResolutionUnitOperationTarget::GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c5f0f0: push   r15
    0x2c5f0f2: push   r14
    0x2c5f0f4: push   r13
    0x2c5f0f6: push   r12
    0x2c5f0f8: push   rbx
    0x2c5f0f9: mov    r14,rsi
    0x2c5f0fc: mov    r12,rdi
    0x2c5f0ff: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2c5f104: mov    r15,rax
    0x2c5f107: add    r12,0xc
    0x2c5f10b: mov    rdi,r12
    0x2c5f10e: call   1f2d150 <Types::StaticArray<GameCore::UnitOperationTypes, 64ul>::size() const@plt>
    0x2c5f113: test   eax,eax
    0x2c5f115: je     2c5f196
    0x2c5f117: xor    ebx,ebx
    0x2c5f119: nop    DWORD PTR [rax+0x0]
    0x2c5f120: mov    rdi,r12
    0x2c5f123: mov    rsi,rbx
    0x2c5f126: call   1f3e770 <Types::StaticArray<GameCore::UnitOperationTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5f12b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5f12e: je     2c5f170
    0x2c5f130: mov    rdi,r12
    0x2c5f133: mov    rsi,rbx
    0x2c5f136: call   1f3e770 <Types::StaticArray<GameCore::UnitOperationTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5f13b: mov    esi,DWORD PTR [rax]
    0x2c5f13d: mov    rdi,r15
    0x2c5f140: call   1fadec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::At(unsigned int) const@plt>
    0x2c5f145: test   rax,rax
    0x2c5f148: je     2c5f170
    0x2c5f14a: mov    rdi,rax
    0x2c5f14d: call   1ee2310 <GameCore::Definition::UnitOperation::GetDescription() const@plt>
    0x2c5f152: mov    r13,rax
    0x2c5f155: mov    rdi,r14
    0x2c5f158: mov    rsi,rbx
    0x2c5f15b: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5f160: mov    rdi,rax
    0x2c5f163: mov    rsi,r13
    0x2c5f166: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5f16b: jmp    2c5f183
    0x2c5f16d: nop    DWORD PTR [rax]
    0x2c5f170: mov    rdi,r14
    0x2c5f173: mov    rsi,rbx
    0x2c5f176: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5f17b: mov    rdi,rax
    0x2c5f17e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5f183: add    rbx,0x1
    0x2c5f187: mov    rdi,r12
    0x2c5f18a: call   1f2d150 <Types::StaticArray<GameCore::UnitOperationTypes, 64ul>::size() const@plt>
    0x2c5f18f: mov    eax,eax
    0x2c5f191: cmp    rbx,rax
    0x2c5f194: jb     2c5f120
    0x2c5f196: pop    rbx
    0x2c5f197: pop    r12
    0x2c5f199: pop    r13
    0x2c5f19b: pop    r14
    0x2c5f19d: pop    r15
    0x2c5f19f: ret
    */
    xp2::unimplemented(0x2c5f0f0);
}

// XP2 pending 0x2c5f210
Serialization::OStream & ResolutionUnitOperationTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5f210: push   rbp
    0x2c5f211: push   r14
    0x2c5f213: push   rbx
    0x2c5f214: sub    rsp,0x10
    0x2c5f218: mov    rbx,rsi
    0x2c5f21b: mov    r14,rdi
    0x2c5f21e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5f226: lea    rsi,[rsp+0xc]
    0x2c5f22b: mov    rdi,rbx
    0x2c5f22e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5f233: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5f237: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c5f23c: mov    rdi,rbx
    0x2c5f23f: mov    esi,ebp
    0x2c5f241: mov    rdx,rax
    0x2c5f244: call   1f21600 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2c5f249: lea    rsi,[r14+0x110]
    0x2c5f250: mov    rdi,rbx
    0x2c5f253: call   1f49e00 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5f258: lea    rsi,[r14+0xc]
    0x2c5f25c: mov    rdi,rbx
    0x2c5f25f: call   1e332a0 <Serialization::OStream& Serialization::operator<< <GameCore::UnitOperationTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::UnitOperationTypes, 64ul> const&)@plt>
    0x2c5f264: mov    rax,rbx
    0x2c5f267: add    rsp,0x10
    0x2c5f26b: pop    rbx
    0x2c5f26c: pop    r14
    0x2c5f26e: pop    rbp
    0x2c5f26f: ret
    */
    xp2::unimplemented(0x2c5f210);
}

// XP2 pending 0x2c5f270
Serialization::IStream & ResolutionUnitOperationTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5f270: push   r14
    0x2c5f272: push   rbx
    0x2c5f273: sub    rsp,0x18
    0x2c5f277: mov    r14,rsi
    0x2c5f27a: mov    rbx,rdi
    0x2c5f27d: lea    rsi,[rsp+0xc]
    0x2c5f282: mov    rdi,r14
    0x2c5f285: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5f28a: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c5f28f: mov    rdi,r14
    0x2c5f292: mov    rsi,rax
    0x2c5f295: call   1f816b0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2c5f29a: mov    DWORD PTR [rbx+0x8],eax
    0x2c5f29d: lea    rsi,[rbx+0x110]
    0x2c5f2a4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5f2a8: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5f2b0: lea    rcx,[rsp+0x14]
    0x2c5f2b5: mov    rdi,r14
    0x2c5f2b8: mov    r8,rsi
    0x2c5f2bb: call   1e39580 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5f2c0: add    rbx,0xc
    0x2c5f2c4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5f2c8: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5f2d0: lea    rcx,[rsp+0x10]
    0x2c5f2d5: mov    rdi,r14
    0x2c5f2d8: mov    rsi,rbx
    0x2c5f2db: mov    r8,rbx
    0x2c5f2de: call   1e5a9c0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::UnitOperationTypes, 64ul>, Types::StaticArray<GameCore::UnitOperationTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::UnitOperationTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::UnitOperationTypes, 64ul>&)@plt>
    0x2c5f2e3: mov    rax,r14
    0x2c5f2e6: add    rsp,0x18
    0x2c5f2ea: pop    rbx
    0x2c5f2eb: pop    r14
    0x2c5f2ed: ret
    */
    xp2::unimplemented(0x2c5f270);
}

// XP2 pending 0x2c5f5c0
ResolutionUnitOperationTarget::ResolutionUnitOperationTarget() {
    /* XP2 assembly
    0x2c5f5c0: push   rbx
    0x2c5f5c1: mov    rbx,rdi
    0x2c5f5c4: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f5c9: mov    rax,QWORD PTR [rip+0xeb19c0]        # 3b10f90 <vtable for GameCore::Congress::ResolutionUnitOperationTarget+0x27aa8>
    0x2c5f5d0: add    rax,0x10
    0x2c5f5d4: mov    QWORD PTR [rbx],rax
    0x2c5f5d7: add    rbx,0x110
    0x2c5f5de: mov    rdi,rbx
    0x2c5f5e1: pop    rbx
    0x2c5f5e2: jmp    1e8ee50 <Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    xp2::unimplemented(0x2c5f5c0);
}

// XP2 pending 0x2c63d20
ResolutionUnitOperationTarget::~ResolutionUnitOperationTarget() {
    /* XP2 assembly
    0x2c63d20: mov    rax,QWORD PTR [rip+0xead269]        # 3b10f90 <vtable for GameCore::Congress::ResolutionUnitOperationTarget+0x27aa8>
    0x2c63d27: add    rax,0x10
    0x2c63d2b: mov    QWORD PTR [rdi],rax
    0x2c63d2e: add    rdi,0x110
    0x2c63d35: jmp    1e5ba30 <Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x2c63d20);
}

} // namespace xp2::GameCore::Congress
