#include "xp2/GameCore/Congress/ResolutionYieldTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c5d790
String::Basic ResolutionYieldTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5d790: push   r14
    0x2c5d792: push   rbx
    0x2c5d793: push   rax
    0x2c5d794: mov    rbx,rsi
    0x2c5d797: mov    r14,rdi
    0x2c5d79a: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c5d79f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5d7a2: mov    rdi,rax
    0x2c5d7a5: call   1ecb780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::Find(unsigned int) const@plt>
    0x2c5d7aa: test   rax,rax
    0x2c5d7ad: je     2c5d7c4
    0x2c5d7af: mov    rdi,rax
    0x2c5d7b2: call   1e13630 <GameCore::Definition::Yield::GetName() const@plt>
    0x2c5d7b7: mov    rdi,r14
    0x2c5d7ba: mov    rsi,rax
    0x2c5d7bd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5d7c2: jmp    2c5d7cc
    0x2c5d7c4: mov    rdi,r14
    0x2c5d7c7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5d7cc: mov    rax,r14
    0x2c5d7cf: add    rsp,0x8
    0x2c5d7d3: pop    rbx
    0x2c5d7d4: pop    r14
    0x2c5d7d6: ret
    */
    xp2::unimplemented(0x2c5d790);
}

// XP2 pending 0x2c5d8f0
void ResolutionYieldTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5d8f0: push   rbp
    0x2c5d8f1: push   r15
    0x2c5d8f3: push   r14
    0x2c5d8f5: push   r13
    0x2c5d8f7: push   r12
    0x2c5d8f9: push   rbx
    0x2c5d8fa: push   rax
    0x2c5d8fb: mov    r14,rdx
    0x2c5d8fe: mov    ebp,esi
    0x2c5d900: mov    rbx,rdi
    0x2c5d903: mov    rdi,r14
    0x2c5d906: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5d90b: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c5d910: mov    r15,rax
    0x2c5d913: add    rbx,0x110
    0x2c5d91a: movsxd rsi,ebp
    0x2c5d91d: mov    rdi,rbx
    0x2c5d920: call   1efceb0 <Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5d925: mov    rbp,rax
    0x2c5d928: mov    rdi,rbp
    0x2c5d92b: call   1e65470 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5d930: mov    rbx,rax
    0x2c5d933: mov    rdi,rbp
    0x2c5d936: call   1fa1b60 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5d93b: mov    r12,rax
    0x2c5d93e: cmp    rbx,r12
    0x2c5d941: je     2c5d98e
    0x2c5d943: mov    r13,rsp
    0x2c5d946: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5d950: mov    esi,DWORD PTR [rbx]
    0x2c5d952: mov    rdi,r15
    0x2c5d955: call   1e7e6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(unsigned int) const@plt>
    0x2c5d95a: test   rax,rax
    0x2c5d95d: je     2c5d985
    0x2c5d95f: mov    rdi,rax
    0x2c5d962: call   1e0fa60 <GameCore::Definition::Yield::GetYieldType() const@plt>
    0x2c5d967: mov    rdi,r13
    0x2c5d96a: mov    rsi,rax
    0x2c5d96d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5d972: mov    rdi,r14
    0x2c5d975: mov    rsi,r13
    0x2c5d978: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5d97d: mov    rdi,r13
    0x2c5d980: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5d985: add    rbx,0x4
    0x2c5d989: cmp    r12,rbx
    0x2c5d98c: jne    2c5d950
    0x2c5d98e: add    rsp,0x8
    0x2c5d992: pop    rbx
    0x2c5d993: pop    r12
    0x2c5d995: pop    r13
    0x2c5d997: pop    r14
    0x2c5d999: pop    r15
    0x2c5d99b: pop    rbp
    0x2c5d99c: ret
    0x2c5d99d: mov    rbx,rax
    0x2c5d9a0: mov    rdi,rsp
    0x2c5d9a3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5d9a8: mov    rdi,rbx
    0x2c5d9ab: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5d8f0);
}

// XP2 pending 0x2c5d9b0
void ResolutionYieldTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5d9b0: push   rbp
    0x2c5d9b1: push   r15
    0x2c5d9b3: push   r14
    0x2c5d9b5: push   r13
    0x2c5d9b7: push   r12
    0x2c5d9b9: push   rbx
    0x2c5d9ba: push   rax
    0x2c5d9bb: mov    r14,rdx
    0x2c5d9be: mov    ebp,esi
    0x2c5d9c0: mov    rbx,rdi
    0x2c5d9c3: mov    rdi,r14
    0x2c5d9c6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5d9cb: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c5d9d0: mov    r15,rax
    0x2c5d9d3: add    rbx,0x110
    0x2c5d9da: movsxd rsi,ebp
    0x2c5d9dd: mov    rdi,rbx
    0x2c5d9e0: call   1efceb0 <Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5d9e5: mov    rbp,rax
    0x2c5d9e8: mov    rdi,rbp
    0x2c5d9eb: call   1e65470 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5d9f0: mov    rbx,rax
    0x2c5d9f3: mov    rdi,rbp
    0x2c5d9f6: call   1fa1b60 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5d9fb: mov    r12,rax
    0x2c5d9fe: cmp    rbx,r12
    0x2c5da01: je     2c5da4e
    0x2c5da03: mov    r13,rsp
    0x2c5da06: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5da10: mov    esi,DWORD PTR [rbx]
    0x2c5da12: mov    rdi,r15
    0x2c5da15: call   1e7e6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(unsigned int) const@plt>
    0x2c5da1a: test   rax,rax
    0x2c5da1d: je     2c5da45
    0x2c5da1f: mov    rdi,rax
    0x2c5da22: call   1e13630 <GameCore::Definition::Yield::GetName() const@plt>
    0x2c5da27: mov    rdi,r13
    0x2c5da2a: mov    rsi,rax
    0x2c5da2d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5da32: mov    rdi,r14
    0x2c5da35: mov    rsi,r13
    0x2c5da38: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5da3d: mov    rdi,r13
    0x2c5da40: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5da45: add    rbx,0x4
    0x2c5da49: cmp    r12,rbx
    0x2c5da4c: jne    2c5da10
    0x2c5da4e: add    rsp,0x8
    0x2c5da52: pop    rbx
    0x2c5da53: pop    r12
    0x2c5da55: pop    r13
    0x2c5da57: pop    r14
    0x2c5da59: pop    r15
    0x2c5da5b: pop    rbp
    0x2c5da5c: ret
    0x2c5da5d: mov    rbx,rax
    0x2c5da60: mov    rdi,rsp
    0x2c5da63: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5da68: mov    rdi,rbx
    0x2c5da6b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5d9b0);
}

// XP2 pending 0x2c5dc20
void ResolutionYieldTarget::GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c5dc20: push   r15
    0x2c5dc22: push   r14
    0x2c5dc24: push   r13
    0x2c5dc26: push   r12
    0x2c5dc28: push   rbx
    0x2c5dc29: mov    r14,rsi
    0x2c5dc2c: mov    r12,rdi
    0x2c5dc2f: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c5dc34: mov    r15,rax
    0x2c5dc37: add    r12,0xc
    0x2c5dc3b: mov    rdi,r12
    0x2c5dc3e: call   1f8c2f0 <Types::StaticArray<GameCore::YieldTypes, 64ul>::size() const@plt>
    0x2c5dc43: test   eax,eax
    0x2c5dc45: je     2c5dcc6
    0x2c5dc47: xor    ebx,ebx
    0x2c5dc49: nop    DWORD PTR [rax+0x0]
    0x2c5dc50: mov    rdi,r12
    0x2c5dc53: mov    rsi,rbx
    0x2c5dc56: call   1e098b0 <Types::StaticArray<GameCore::YieldTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5dc5b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5dc5e: je     2c5dca0
    0x2c5dc60: mov    rdi,r12
    0x2c5dc63: mov    rsi,rbx
    0x2c5dc66: call   1e098b0 <Types::StaticArray<GameCore::YieldTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5dc6b: mov    esi,DWORD PTR [rax]
    0x2c5dc6d: mov    rdi,r15
    0x2c5dc70: call   1e7e6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(unsigned int) const@plt>
    0x2c5dc75: test   rax,rax
    0x2c5dc78: je     2c5dca0
    0x2c5dc7a: mov    rdi,rax
    0x2c5dc7d: call   1e13630 <GameCore::Definition::Yield::GetName() const@plt>
    0x2c5dc82: mov    r13,rax
    0x2c5dc85: mov    rdi,r14
    0x2c5dc88: mov    rsi,rbx
    0x2c5dc8b: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5dc90: mov    rdi,rax
    0x2c5dc93: mov    rsi,r13
    0x2c5dc96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5dc9b: jmp    2c5dcb3
    0x2c5dc9d: nop    DWORD PTR [rax]
    0x2c5dca0: mov    rdi,r14
    0x2c5dca3: mov    rsi,rbx
    0x2c5dca6: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5dcab: mov    rdi,rax
    0x2c5dcae: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5dcb3: add    rbx,0x1
    0x2c5dcb7: mov    rdi,r12
    0x2c5dcba: call   1f8c2f0 <Types::StaticArray<GameCore::YieldTypes, 64ul>::size() const@plt>
    0x2c5dcbf: mov    eax,eax
    0x2c5dcc1: cmp    rbx,rax
    0x2c5dcc4: jb     2c5dc50
    0x2c5dcc6: pop    rbx
    0x2c5dcc7: pop    r12
    0x2c5dcc9: pop    r13
    0x2c5dccb: pop    r14
    0x2c5dccd: pop    r15
    0x2c5dccf: ret
    */
    xp2::unimplemented(0x2c5dc20);
}

// XP2 pending 0x2c5dd40
Serialization::OStream & ResolutionYieldTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5dd40: push   rbp
    0x2c5dd41: push   r14
    0x2c5dd43: push   rbx
    0x2c5dd44: sub    rsp,0x10
    0x2c5dd48: mov    rbx,rsi
    0x2c5dd4b: mov    r14,rdi
    0x2c5dd4e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5dd56: lea    rsi,[rsp+0xc]
    0x2c5dd5b: mov    rdi,rbx
    0x2c5dd5e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5dd63: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5dd67: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c5dd6c: mov    rdi,rbx
    0x2c5dd6f: mov    esi,ebp
    0x2c5dd71: mov    rdx,rax
    0x2c5dd74: call   1f8fcd0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x2c5dd79: lea    rsi,[r14+0x110]
    0x2c5dd80: mov    rdi,rbx
    0x2c5dd83: call   1fb4aa0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5dd88: lea    rsi,[r14+0xc]
    0x2c5dd8c: mov    rdi,rbx
    0x2c5dd8f: call   1eb0520 <Serialization::OStream& Serialization::operator<< <GameCore::YieldTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::YieldTypes, 64ul> const&)@plt>
    0x2c5dd94: mov    rax,rbx
    0x2c5dd97: add    rsp,0x10
    0x2c5dd9b: pop    rbx
    0x2c5dd9c: pop    r14
    0x2c5dd9e: pop    rbp
    0x2c5dd9f: ret
    */
    xp2::unimplemented(0x2c5dd40);
}

// XP2 pending 0x2c5dda0
Serialization::IStream & ResolutionYieldTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5dda0: push   r14
    0x2c5dda2: push   rbx
    0x2c5dda3: sub    rsp,0x18
    0x2c5dda7: mov    r14,rsi
    0x2c5ddaa: mov    rbx,rdi
    0x2c5ddad: lea    rsi,[rsp+0xc]
    0x2c5ddb2: mov    rdi,r14
    0x2c5ddb5: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5ddba: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c5ddbf: mov    rdi,r14
    0x2c5ddc2: mov    rsi,rax
    0x2c5ddc5: call   1e7f250 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x2c5ddca: mov    DWORD PTR [rbx+0x8],eax
    0x2c5ddcd: lea    rsi,[rbx+0x110]
    0x2c5ddd4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5ddd8: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5dde0: lea    rcx,[rsp+0x14]
    0x2c5dde5: mov    rdi,r14
    0x2c5dde8: mov    r8,rsi
    0x2c5ddeb: call   1e62ff0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5ddf0: add    rbx,0xc
    0x2c5ddf4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5ddf8: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5de00: lea    rcx,[rsp+0x10]
    0x2c5de05: mov    rdi,r14
    0x2c5de08: mov    rsi,rbx
    0x2c5de0b: mov    r8,rbx
    0x2c5de0e: call   1e0e040 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::YieldTypes, 64ul>, Types::StaticArray<GameCore::YieldTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::YieldTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::YieldTypes, 64ul>&)@plt>
    0x2c5de13: mov    rax,r14
    0x2c5de16: add    rsp,0x18
    0x2c5de1a: pop    rbx
    0x2c5de1b: pop    r14
    0x2c5de1d: ret
    */
    xp2::unimplemented(0x2c5dda0);
}

// XP2 pending 0x2c5f530
ResolutionYieldTarget::ResolutionYieldTarget() {
    /* XP2 assembly
    0x2c5f530: push   rbx
    0x2c5f531: mov    rbx,rdi
    0x2c5f534: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f539: mov    rax,QWORD PTR [rip+0xec1c20]        # 3b21160 <vtable for GameCore::Congress::ResolutionYieldTarget+0x38158>
    0x2c5f540: add    rax,0x10
    0x2c5f544: mov    QWORD PTR [rbx],rax
    0x2c5f547: add    rbx,0x110
    0x2c5f54e: mov    rdi,rbx
    0x2c5f551: pop    rbx
    0x2c5f552: jmp    1e49720 <Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    xp2::unimplemented(0x2c5f530);
}

// XP2 pending 0x2c63960
ResolutionYieldTarget::~ResolutionYieldTarget() {
    /* XP2 assembly
    0x2c63960: mov    rax,QWORD PTR [rip+0xebd7f9]        # 3b21160 <vtable for GameCore::Congress::ResolutionYieldTarget+0x38158>
    0x2c63967: add    rax,0x10
    0x2c6396b: mov    QWORD PTR [rdi],rax
    0x2c6396e: add    rdi,0x110
    0x2c63975: jmp    1e333a0 <Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x2c63960);
}

} // namespace xp2::GameCore::Congress
