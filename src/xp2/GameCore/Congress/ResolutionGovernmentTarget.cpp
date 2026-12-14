#include "xp2/GameCore/Congress/ResolutionGovernmentTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c5adf0
String::Basic ResolutionGovernmentTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5adf0: push   r14
    0x2c5adf2: push   rbx
    0x2c5adf3: push   rax
    0x2c5adf4: mov    rbx,rsi
    0x2c5adf7: mov    r14,rdi
    0x2c5adfa: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c5adff: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5ae02: mov    rdi,rax
    0x2c5ae05: call   1eeb9f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::Find(unsigned int) const@plt>
    0x2c5ae0a: test   rax,rax
    0x2c5ae0d: je     2c5ae24
    0x2c5ae0f: mov    rdi,rax
    0x2c5ae12: call   1e59f20 <GameCore::Definition::Government::GetName() const@plt>
    0x2c5ae17: mov    rdi,r14
    0x2c5ae1a: mov    rsi,rax
    0x2c5ae1d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5ae22: jmp    2c5ae2c
    0x2c5ae24: mov    rdi,r14
    0x2c5ae27: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5ae2c: mov    rax,r14
    0x2c5ae2f: add    rsp,0x8
    0x2c5ae33: pop    rbx
    0x2c5ae34: pop    r14
    0x2c5ae36: ret
    */
    xp2::unimplemented(0x2c5adf0);
}

// XP2 pending 0x2c5af50
void ResolutionGovernmentTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5af50: push   rbp
    0x2c5af51: push   r15
    0x2c5af53: push   r14
    0x2c5af55: push   r13
    0x2c5af57: push   r12
    0x2c5af59: push   rbx
    0x2c5af5a: push   rax
    0x2c5af5b: mov    r14,rdx
    0x2c5af5e: mov    ebp,esi
    0x2c5af60: mov    rbx,rdi
    0x2c5af63: mov    rdi,r14
    0x2c5af66: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5af6b: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c5af70: mov    r15,rax
    0x2c5af73: add    rbx,0x110
    0x2c5af7a: movsxd rsi,ebp
    0x2c5af7d: mov    rdi,rbx
    0x2c5af80: call   1ec05c0 <Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5af85: mov    rbp,rax
    0x2c5af88: mov    rdi,rbp
    0x2c5af8b: call   1f39230 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5af90: mov    rbx,rax
    0x2c5af93: mov    rdi,rbp
    0x2c5af96: call   1e05eb0 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5af9b: mov    r12,rax
    0x2c5af9e: cmp    rbx,r12
    0x2c5afa1: je     2c5afee
    0x2c5afa3: mov    r13,rsp
    0x2c5afa6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5afb0: mov    esi,DWORD PTR [rbx]
    0x2c5afb2: mov    rdi,r15
    0x2c5afb5: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2c5afba: test   rax,rax
    0x2c5afbd: je     2c5afe5
    0x2c5afbf: mov    rdi,rax
    0x2c5afc2: call   1f2c3c0 <GameCore::Definition::Government::GetGovernmentType() const@plt>
    0x2c5afc7: mov    rdi,r13
    0x2c5afca: mov    rsi,rax
    0x2c5afcd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5afd2: mov    rdi,r14
    0x2c5afd5: mov    rsi,r13
    0x2c5afd8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5afdd: mov    rdi,r13
    0x2c5afe0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5afe5: add    rbx,0x4
    0x2c5afe9: cmp    r12,rbx
    0x2c5afec: jne    2c5afb0
    0x2c5afee: add    rsp,0x8
    0x2c5aff2: pop    rbx
    0x2c5aff3: pop    r12
    0x2c5aff5: pop    r13
    0x2c5aff7: pop    r14
    0x2c5aff9: pop    r15
    0x2c5affb: pop    rbp
    0x2c5affc: ret
    0x2c5affd: mov    rbx,rax
    0x2c5b000: mov    rdi,rsp
    0x2c5b003: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5b008: mov    rdi,rbx
    0x2c5b00b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5af50);
}

// XP2 pending 0x2c5b010
void ResolutionGovernmentTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5b010: push   rbp
    0x2c5b011: push   r15
    0x2c5b013: push   r14
    0x2c5b015: push   r13
    0x2c5b017: push   r12
    0x2c5b019: push   rbx
    0x2c5b01a: push   rax
    0x2c5b01b: mov    r14,rdx
    0x2c5b01e: mov    ebp,esi
    0x2c5b020: mov    rbx,rdi
    0x2c5b023: mov    rdi,r14
    0x2c5b026: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5b02b: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c5b030: mov    r15,rax
    0x2c5b033: add    rbx,0x110
    0x2c5b03a: movsxd rsi,ebp
    0x2c5b03d: mov    rdi,rbx
    0x2c5b040: call   1ec05c0 <Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5b045: mov    rbp,rax
    0x2c5b048: mov    rdi,rbp
    0x2c5b04b: call   1f39230 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5b050: mov    rbx,rax
    0x2c5b053: mov    rdi,rbp
    0x2c5b056: call   1e05eb0 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5b05b: mov    r12,rax
    0x2c5b05e: cmp    rbx,r12
    0x2c5b061: je     2c5b0ae
    0x2c5b063: mov    r13,rsp
    0x2c5b066: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5b070: mov    esi,DWORD PTR [rbx]
    0x2c5b072: mov    rdi,r15
    0x2c5b075: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2c5b07a: test   rax,rax
    0x2c5b07d: je     2c5b0a5
    0x2c5b07f: mov    rdi,rax
    0x2c5b082: call   1e59f20 <GameCore::Definition::Government::GetName() const@plt>
    0x2c5b087: mov    rdi,r13
    0x2c5b08a: mov    rsi,rax
    0x2c5b08d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5b092: mov    rdi,r14
    0x2c5b095: mov    rsi,r13
    0x2c5b098: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5b09d: mov    rdi,r13
    0x2c5b0a0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5b0a5: add    rbx,0x4
    0x2c5b0a9: cmp    r12,rbx
    0x2c5b0ac: jne    2c5b070
    0x2c5b0ae: add    rsp,0x8
    0x2c5b0b2: pop    rbx
    0x2c5b0b3: pop    r12
    0x2c5b0b5: pop    r13
    0x2c5b0b7: pop    r14
    0x2c5b0b9: pop    r15
    0x2c5b0bb: pop    rbp
    0x2c5b0bc: ret
    0x2c5b0bd: mov    rbx,rax
    0x2c5b0c0: mov    rdi,rsp
    0x2c5b0c3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5b0c8: mov    rdi,rbx
    0x2c5b0cb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5b010);
}

// XP2 pending 0x2c5b280
void ResolutionGovernmentTarget::GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c5b280: push   r15
    0x2c5b282: push   r14
    0x2c5b284: push   r13
    0x2c5b286: push   r12
    0x2c5b288: push   rbx
    0x2c5b289: mov    r14,rsi
    0x2c5b28c: mov    r12,rdi
    0x2c5b28f: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c5b294: mov    r15,rax
    0x2c5b297: add    r12,0xc
    0x2c5b29b: mov    rdi,r12
    0x2c5b29e: call   1e88b30 <Types::StaticArray<GameCore::GovernmentTypes, 64ul>::size() const@plt>
    0x2c5b2a3: test   eax,eax
    0x2c5b2a5: je     2c5b326
    0x2c5b2a7: xor    ebx,ebx
    0x2c5b2a9: nop    DWORD PTR [rax+0x0]
    0x2c5b2b0: mov    rdi,r12
    0x2c5b2b3: mov    rsi,rbx
    0x2c5b2b6: call   1e29b50 <Types::StaticArray<GameCore::GovernmentTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5b2bb: cmp    DWORD PTR [rax],0xffffffff
    0x2c5b2be: je     2c5b300
    0x2c5b2c0: mov    rdi,r12
    0x2c5b2c3: mov    rsi,rbx
    0x2c5b2c6: call   1e29b50 <Types::StaticArray<GameCore::GovernmentTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5b2cb: mov    esi,DWORD PTR [rax]
    0x2c5b2cd: mov    rdi,r15
    0x2c5b2d0: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2c5b2d5: test   rax,rax
    0x2c5b2d8: je     2c5b300
    0x2c5b2da: mov    rdi,rax
    0x2c5b2dd: call   1e59f20 <GameCore::Definition::Government::GetName() const@plt>
    0x2c5b2e2: mov    r13,rax
    0x2c5b2e5: mov    rdi,r14
    0x2c5b2e8: mov    rsi,rbx
    0x2c5b2eb: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5b2f0: mov    rdi,rax
    0x2c5b2f3: mov    rsi,r13
    0x2c5b2f6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5b2fb: jmp    2c5b313
    0x2c5b2fd: nop    DWORD PTR [rax]
    0x2c5b300: mov    rdi,r14
    0x2c5b303: mov    rsi,rbx
    0x2c5b306: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5b30b: mov    rdi,rax
    0x2c5b30e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5b313: add    rbx,0x1
    0x2c5b317: mov    rdi,r12
    0x2c5b31a: call   1e88b30 <Types::StaticArray<GameCore::GovernmentTypes, 64ul>::size() const@plt>
    0x2c5b31f: mov    eax,eax
    0x2c5b321: cmp    rbx,rax
    0x2c5b324: jb     2c5b2b0
    0x2c5b326: pop    rbx
    0x2c5b327: pop    r12
    0x2c5b329: pop    r13
    0x2c5b32b: pop    r14
    0x2c5b32d: pop    r15
    0x2c5b32f: ret
    */
    xp2::unimplemented(0x2c5b280);
}

// XP2 pending 0x2c5b3a0
Serialization::OStream & ResolutionGovernmentTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5b3a0: push   rbp
    0x2c5b3a1: push   r14
    0x2c5b3a3: push   rbx
    0x2c5b3a4: sub    rsp,0x10
    0x2c5b3a8: mov    rbx,rsi
    0x2c5b3ab: mov    r14,rdi
    0x2c5b3ae: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5b3b6: lea    rsi,[rsp+0xc]
    0x2c5b3bb: mov    rdi,rbx
    0x2c5b3be: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5b3c3: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5b3c7: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c5b3cc: mov    rdi,rbx
    0x2c5b3cf: mov    esi,ebp
    0x2c5b3d1: mov    rdx,rax
    0x2c5b3d4: call   1f696d0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> const&)@plt>
    0x2c5b3d9: lea    rsi,[r14+0x110]
    0x2c5b3e0: mov    rdi,rbx
    0x2c5b3e3: call   1f7c340 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5b3e8: lea    rsi,[r14+0xc]
    0x2c5b3ec: mov    rdi,rbx
    0x2c5b3ef: call   1eece40 <Serialization::OStream& Serialization::operator<< <GameCore::GovernmentTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::GovernmentTypes, 64ul> const&)@plt>
    0x2c5b3f4: mov    rax,rbx
    0x2c5b3f7: add    rsp,0x10
    0x2c5b3fb: pop    rbx
    0x2c5b3fc: pop    r14
    0x2c5b3fe: pop    rbp
    0x2c5b3ff: ret
    */
    xp2::unimplemented(0x2c5b3a0);
}

// XP2 pending 0x2c5b400
Serialization::IStream & ResolutionGovernmentTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5b400: push   r14
    0x2c5b402: push   rbx
    0x2c5b403: sub    rsp,0x18
    0x2c5b407: mov    r14,rsi
    0x2c5b40a: mov    rbx,rdi
    0x2c5b40d: lea    rsi,[rsp+0xc]
    0x2c5b412: mov    rdi,r14
    0x2c5b415: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5b41a: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c5b41f: mov    rdi,r14
    0x2c5b422: mov    rsi,rax
    0x2c5b425: call   1eeb8f0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> const&)@plt>
    0x2c5b42a: mov    DWORD PTR [rbx+0x8],eax
    0x2c5b42d: lea    rsi,[rbx+0x110]
    0x2c5b434: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5b438: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5b440: lea    rcx,[rsp+0x14]
    0x2c5b445: mov    rdi,r14
    0x2c5b448: mov    r8,rsi
    0x2c5b44b: call   1ea7800 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5b450: add    rbx,0xc
    0x2c5b454: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5b458: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5b460: lea    rcx,[rsp+0x10]
    0x2c5b465: mov    rdi,r14
    0x2c5b468: mov    rsi,rbx
    0x2c5b46b: mov    r8,rbx
    0x2c5b46e: call   1f27400 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::GovernmentTypes, 64ul>, Types::StaticArray<GameCore::GovernmentTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::GovernmentTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::GovernmentTypes, 64ul>&)@plt>
    0x2c5b473: mov    rax,r14
    0x2c5b476: add    rsp,0x18
    0x2c5b47a: pop    rbx
    0x2c5b47b: pop    r14
    0x2c5b47d: ret
    */
    xp2::unimplemented(0x2c5b400);
}

// XP2 pending 0x2c5f410
ResolutionGovernmentTarget::ResolutionGovernmentTarget() {
    /* XP2 assembly
    0x2c5f410: push   rbx
    0x2c5f411: mov    rbx,rdi
    0x2c5f414: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f419: mov    rax,QWORD PTR [rip+0xeb56e0]        # 3b14b00 <vtable for GameCore::Congress::ResolutionGovernmentTarget+0x2c4b8>
    0x2c5f420: add    rax,0x10
    0x2c5f424: mov    QWORD PTR [rbx],rax
    0x2c5f427: add    rbx,0x110
    0x2c5f42e: mov    rdi,rbx
    0x2c5f431: pop    rbx
    0x2c5f432: jmp    1e50950 <Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    xp2::unimplemented(0x2c5f410);
}

// XP2 pending 0x2c631e0
ResolutionGovernmentTarget::~ResolutionGovernmentTarget() {
    /* XP2 assembly
    0x2c631e0: mov    rax,QWORD PTR [rip+0xeb1919]        # 3b14b00 <vtable for GameCore::Congress::ResolutionGovernmentTarget+0x2c4b8>
    0x2c631e7: add    rax,0x10
    0x2c631eb: mov    QWORD PTR [rdi],rax
    0x2c631ee: add    rdi,0x110
    0x2c631f5: jmp    1e1d240 <Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x2c631e0);
}

} // namespace xp2::GameCore::Congress
