#include "xp2/GameCore/Congress/ResolutionGovernorTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c5d0a0
String::Basic ResolutionGovernorTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5d0a0: push   r14
    0x2c5d0a2: push   rbx
    0x2c5d0a3: push   rax
    0x2c5d0a4: mov    rbx,rsi
    0x2c5d0a7: mov    r14,rdi
    0x2c5d0aa: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2c5d0af: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5d0b2: mov    rdi,rax
    0x2c5d0b5: call   1f23680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::Find(unsigned int) const@plt>
    0x2c5d0ba: test   rax,rax
    0x2c5d0bd: je     2c5d0d4
    0x2c5d0bf: mov    rdi,rax
    0x2c5d0c2: call   1e41d50 <GameCore::Definition::Governor::GetName() const@plt>
    0x2c5d0c7: mov    rdi,r14
    0x2c5d0ca: mov    rsi,rax
    0x2c5d0cd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5d0d2: jmp    2c5d0dc
    0x2c5d0d4: mov    rdi,r14
    0x2c5d0d7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5d0dc: mov    rax,r14
    0x2c5d0df: add    rsp,0x8
    0x2c5d0e3: pop    rbx
    0x2c5d0e4: pop    r14
    0x2c5d0e6: ret
    */
    xp2::unimplemented(0x2c5d0a0);
}

// XP2 pending 0x2c5d200
void ResolutionGovernorTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5d200: push   rbp
    0x2c5d201: push   r15
    0x2c5d203: push   r14
    0x2c5d205: push   r13
    0x2c5d207: push   r12
    0x2c5d209: push   rbx
    0x2c5d20a: push   rax
    0x2c5d20b: mov    r14,rdx
    0x2c5d20e: mov    ebp,esi
    0x2c5d210: mov    rbx,rdi
    0x2c5d213: mov    rdi,r14
    0x2c5d216: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5d21b: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2c5d220: mov    r15,rax
    0x2c5d223: add    rbx,0x110
    0x2c5d22a: movsxd rsi,ebp
    0x2c5d22d: mov    rdi,rbx
    0x2c5d230: call   1ee5ca0 <Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5d235: mov    rbp,rax
    0x2c5d238: mov    rdi,rbp
    0x2c5d23b: call   1e25d00 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5d240: mov    rbx,rax
    0x2c5d243: mov    rdi,rbp
    0x2c5d246: call   1e6a760 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5d24b: mov    r12,rax
    0x2c5d24e: cmp    rbx,r12
    0x2c5d251: je     2c5d29e
    0x2c5d253: mov    r13,rsp
    0x2c5d256: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5d260: mov    esi,DWORD PTR [rbx]
    0x2c5d262: mov    rdi,r15
    0x2c5d265: call   1e401e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::At(unsigned int) const@plt>
    0x2c5d26a: test   rax,rax
    0x2c5d26d: je     2c5d295
    0x2c5d26f: mov    rdi,rax
    0x2c5d272: call   1f694b0 <GameCore::Definition::Governor::GetGovernorType() const@plt>
    0x2c5d277: mov    rdi,r13
    0x2c5d27a: mov    rsi,rax
    0x2c5d27d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5d282: mov    rdi,r14
    0x2c5d285: mov    rsi,r13
    0x2c5d288: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5d28d: mov    rdi,r13
    0x2c5d290: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5d295: add    rbx,0x4
    0x2c5d299: cmp    r12,rbx
    0x2c5d29c: jne    2c5d260
    0x2c5d29e: add    rsp,0x8
    0x2c5d2a2: pop    rbx
    0x2c5d2a3: pop    r12
    0x2c5d2a5: pop    r13
    0x2c5d2a7: pop    r14
    0x2c5d2a9: pop    r15
    0x2c5d2ab: pop    rbp
    0x2c5d2ac: ret
    0x2c5d2ad: mov    rbx,rax
    0x2c5d2b0: mov    rdi,rsp
    0x2c5d2b3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5d2b8: mov    rdi,rbx
    0x2c5d2bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5d200);
}

// XP2 pending 0x2c5d2c0
void ResolutionGovernorTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5d2c0: push   rbp
    0x2c5d2c1: push   r15
    0x2c5d2c3: push   r14
    0x2c5d2c5: push   r13
    0x2c5d2c7: push   r12
    0x2c5d2c9: push   rbx
    0x2c5d2ca: push   rax
    0x2c5d2cb: mov    r14,rdx
    0x2c5d2ce: mov    ebp,esi
    0x2c5d2d0: mov    rbx,rdi
    0x2c5d2d3: mov    rdi,r14
    0x2c5d2d6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5d2db: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2c5d2e0: mov    r15,rax
    0x2c5d2e3: add    rbx,0x110
    0x2c5d2ea: movsxd rsi,ebp
    0x2c5d2ed: mov    rdi,rbx
    0x2c5d2f0: call   1ee5ca0 <Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5d2f5: mov    rbp,rax
    0x2c5d2f8: mov    rdi,rbp
    0x2c5d2fb: call   1e25d00 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5d300: mov    rbx,rax
    0x2c5d303: mov    rdi,rbp
    0x2c5d306: call   1e6a760 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5d30b: mov    r12,rax
    0x2c5d30e: cmp    rbx,r12
    0x2c5d311: je     2c5d35e
    0x2c5d313: mov    r13,rsp
    0x2c5d316: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5d320: mov    esi,DWORD PTR [rbx]
    0x2c5d322: mov    rdi,r15
    0x2c5d325: call   1e401e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::At(unsigned int) const@plt>
    0x2c5d32a: test   rax,rax
    0x2c5d32d: je     2c5d355
    0x2c5d32f: mov    rdi,rax
    0x2c5d332: call   1e41d50 <GameCore::Definition::Governor::GetName() const@plt>
    0x2c5d337: mov    rdi,r13
    0x2c5d33a: mov    rsi,rax
    0x2c5d33d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5d342: mov    rdi,r14
    0x2c5d345: mov    rsi,r13
    0x2c5d348: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5d34d: mov    rdi,r13
    0x2c5d350: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5d355: add    rbx,0x4
    0x2c5d359: cmp    r12,rbx
    0x2c5d35c: jne    2c5d320
    0x2c5d35e: add    rsp,0x8
    0x2c5d362: pop    rbx
    0x2c5d363: pop    r12
    0x2c5d365: pop    r13
    0x2c5d367: pop    r14
    0x2c5d369: pop    r15
    0x2c5d36b: pop    rbp
    0x2c5d36c: ret
    0x2c5d36d: mov    rbx,rax
    0x2c5d370: mov    rdi,rsp
    0x2c5d373: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5d378: mov    rdi,rbx
    0x2c5d37b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5d2c0);
}

// XP2 pending 0x2c5d530
void ResolutionGovernorTarget::GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c5d530: push   r15
    0x2c5d532: push   r14
    0x2c5d534: push   r13
    0x2c5d536: push   r12
    0x2c5d538: push   rbx
    0x2c5d539: mov    r14,rsi
    0x2c5d53c: mov    r12,rdi
    0x2c5d53f: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2c5d544: mov    r15,rax
    0x2c5d547: add    r12,0xc
    0x2c5d54b: mov    rdi,r12
    0x2c5d54e: call   1f250f0 <Types::StaticArray<GameCore::GovernorTypes, 64ul>::size() const@plt>
    0x2c5d553: test   eax,eax
    0x2c5d555: je     2c5d5d6
    0x2c5d557: xor    ebx,ebx
    0x2c5d559: nop    DWORD PTR [rax+0x0]
    0x2c5d560: mov    rdi,r12
    0x2c5d563: mov    rsi,rbx
    0x2c5d566: call   1e55fd0 <Types::StaticArray<GameCore::GovernorTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5d56b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5d56e: je     2c5d5b0
    0x2c5d570: mov    rdi,r12
    0x2c5d573: mov    rsi,rbx
    0x2c5d576: call   1e55fd0 <Types::StaticArray<GameCore::GovernorTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5d57b: mov    esi,DWORD PTR [rax]
    0x2c5d57d: mov    rdi,r15
    0x2c5d580: call   1e401e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::At(unsigned int) const@plt>
    0x2c5d585: test   rax,rax
    0x2c5d588: je     2c5d5b0
    0x2c5d58a: mov    rdi,rax
    0x2c5d58d: call   1e41d50 <GameCore::Definition::Governor::GetName() const@plt>
    0x2c5d592: mov    r13,rax
    0x2c5d595: mov    rdi,r14
    0x2c5d598: mov    rsi,rbx
    0x2c5d59b: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5d5a0: mov    rdi,rax
    0x2c5d5a3: mov    rsi,r13
    0x2c5d5a6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5d5ab: jmp    2c5d5c3
    0x2c5d5ad: nop    DWORD PTR [rax]
    0x2c5d5b0: mov    rdi,r14
    0x2c5d5b3: mov    rsi,rbx
    0x2c5d5b6: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5d5bb: mov    rdi,rax
    0x2c5d5be: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5d5c3: add    rbx,0x1
    0x2c5d5c7: mov    rdi,r12
    0x2c5d5ca: call   1f250f0 <Types::StaticArray<GameCore::GovernorTypes, 64ul>::size() const@plt>
    0x2c5d5cf: mov    eax,eax
    0x2c5d5d1: cmp    rbx,rax
    0x2c5d5d4: jb     2c5d560
    0x2c5d5d6: pop    rbx
    0x2c5d5d7: pop    r12
    0x2c5d5d9: pop    r13
    0x2c5d5db: pop    r14
    0x2c5d5dd: pop    r15
    0x2c5d5df: ret
    */
    xp2::unimplemented(0x2c5d530);
}

// XP2 pending 0x2c5d650
Serialization::OStream & ResolutionGovernorTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5d650: push   rbp
    0x2c5d651: push   r14
    0x2c5d653: push   rbx
    0x2c5d654: sub    rsp,0x10
    0x2c5d658: mov    rbx,rsi
    0x2c5d65b: mov    r14,rdi
    0x2c5d65e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5d666: lea    rsi,[rsp+0xc]
    0x2c5d66b: mov    rdi,rbx
    0x2c5d66e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5d673: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5d677: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2c5d67c: mov    rdi,rbx
    0x2c5d67f: mov    esi,ebp
    0x2c5d681: mov    rdx,rax
    0x2c5d684: call   1eec370 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> const&)@plt>
    0x2c5d689: lea    rsi,[r14+0x110]
    0x2c5d690: mov    rdi,rbx
    0x2c5d693: call   1ec2fd0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5d698: lea    rsi,[r14+0xc]
    0x2c5d69c: mov    rdi,rbx
    0x2c5d69f: call   1f5c890 <Serialization::OStream& Serialization::operator<< <GameCore::GovernorTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::GovernorTypes, 64ul> const&)@plt>
    0x2c5d6a4: mov    rax,rbx
    0x2c5d6a7: add    rsp,0x10
    0x2c5d6ab: pop    rbx
    0x2c5d6ac: pop    r14
    0x2c5d6ae: pop    rbp
    0x2c5d6af: ret
    */
    xp2::unimplemented(0x2c5d650);
}

// XP2 pending 0x2c5d6b0
Serialization::IStream & ResolutionGovernorTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5d6b0: push   r14
    0x2c5d6b2: push   rbx
    0x2c5d6b3: sub    rsp,0x18
    0x2c5d6b7: mov    r14,rsi
    0x2c5d6ba: mov    rbx,rdi
    0x2c5d6bd: lea    rsi,[rsp+0xc]
    0x2c5d6c2: mov    rdi,r14
    0x2c5d6c5: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5d6ca: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2c5d6cf: mov    rdi,r14
    0x2c5d6d2: mov    rsi,rax
    0x2c5d6d5: call   1f65ce0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> const&)@plt>
    0x2c5d6da: mov    DWORD PTR [rbx+0x8],eax
    0x2c5d6dd: lea    rsi,[rbx+0x110]
    0x2c5d6e4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5d6e8: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5d6f0: lea    rcx,[rsp+0x14]
    0x2c5d6f5: mov    rdi,r14
    0x2c5d6f8: mov    r8,rsi
    0x2c5d6fb: call   1f916c0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5d700: add    rbx,0xc
    0x2c5d704: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5d708: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5d710: lea    rcx,[rsp+0x10]
    0x2c5d715: mov    rdi,r14
    0x2c5d718: mov    rsi,rbx
    0x2c5d71b: mov    r8,rbx
    0x2c5d71e: call   1f25040 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::GovernorTypes, 64ul>, Types::StaticArray<GameCore::GovernorTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::GovernorTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::GovernorTypes, 64ul>&)@plt>
    0x2c5d723: mov    rax,r14
    0x2c5d726: add    rsp,0x18
    0x2c5d72a: pop    rbx
    0x2c5d72b: pop    r14
    0x2c5d72d: ret
    */
    xp2::unimplemented(0x2c5d6b0);
}

// XP2 pending 0x2c5f500
ResolutionGovernorTarget::ResolutionGovernorTarget() {
    /* XP2 assembly
    0x2c5f500: push   rbx
    0x2c5f501: mov    rbx,rdi
    0x2c5f504: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f509: mov    rax,QWORD PTR [rip+0xeb4e00]        # 3b14310 <vtable for GameCore::Congress::ResolutionGovernorTarget+0x2b4a8>
    0x2c5f510: add    rax,0x10
    0x2c5f514: mov    QWORD PTR [rbx],rax
    0x2c5f517: add    rbx,0x110
    0x2c5f51e: mov    rdi,rbx
    0x2c5f521: pop    rbx
    0x2c5f522: jmp    1ee0f30 <Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    xp2::unimplemented(0x2c5f500);
}

// XP2 pending 0x2c63820
ResolutionGovernorTarget::~ResolutionGovernorTarget() {
    /* XP2 assembly
    0x2c63820: mov    rax,QWORD PTR [rip+0xeb0ae9]        # 3b14310 <vtable for GameCore::Congress::ResolutionGovernorTarget+0x2b4a8>
    0x2c63827: add    rax,0x10
    0x2c6382b: mov    QWORD PTR [rdi],rax
    0x2c6382e: add    rdi,0x110
    0x2c63835: jmp    1f04f40 <Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x2c63820);
}

} // namespace xp2::GameCore::Congress
