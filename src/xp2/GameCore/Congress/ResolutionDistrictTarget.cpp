#include "xp2/GameCore/Congress/ResolutionDistrictTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c5a010
String::Basic ResolutionDistrictTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5a010: push   r14
    0x2c5a012: push   rbx
    0x2c5a013: push   rax
    0x2c5a014: mov    rbx,rsi
    0x2c5a017: mov    r14,rdi
    0x2c5a01a: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c5a01f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5a022: mov    rdi,rax
    0x2c5a025: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x2c5a02a: test   rax,rax
    0x2c5a02d: je     2c5a044
    0x2c5a02f: mov    rdi,rax
    0x2c5a032: call   1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2c5a037: mov    rdi,r14
    0x2c5a03a: mov    rsi,rax
    0x2c5a03d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5a042: jmp    2c5a04c
    0x2c5a044: mov    rdi,r14
    0x2c5a047: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5a04c: mov    rax,r14
    0x2c5a04f: add    rsp,0x8
    0x2c5a053: pop    rbx
    0x2c5a054: pop    r14
    0x2c5a056: ret
    */
    xp2::unimplemented(0x2c5a010);
}

// XP2 pending 0x2c5a170
void ResolutionDistrictTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5a170: push   rbp
    0x2c5a171: push   r15
    0x2c5a173: push   r14
    0x2c5a175: push   r13
    0x2c5a177: push   r12
    0x2c5a179: push   rbx
    0x2c5a17a: push   rax
    0x2c5a17b: mov    r14,rdx
    0x2c5a17e: mov    ebp,esi
    0x2c5a180: mov    rbx,rdi
    0x2c5a183: mov    rdi,r14
    0x2c5a186: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5a18b: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c5a190: mov    r15,rax
    0x2c5a193: add    rbx,0x110
    0x2c5a19a: movsxd rsi,ebp
    0x2c5a19d: mov    rdi,rbx
    0x2c5a1a0: call   1ed4cd0 <Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5a1a5: mov    rbp,rax
    0x2c5a1a8: mov    rdi,rbp
    0x2c5a1ab: call   1ee5140 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5a1b0: mov    rbx,rax
    0x2c5a1b3: mov    rdi,rbp
    0x2c5a1b6: call   1eed670 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5a1bb: mov    r12,rax
    0x2c5a1be: cmp    rbx,r12
    0x2c5a1c1: je     2c5a20e
    0x2c5a1c3: mov    r13,rsp
    0x2c5a1c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5a1d0: mov    esi,DWORD PTR [rbx]
    0x2c5a1d2: mov    rdi,r15
    0x2c5a1d5: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2c5a1da: test   rax,rax
    0x2c5a1dd: je     2c5a205
    0x2c5a1df: mov    rdi,rax
    0x2c5a1e2: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x2c5a1e7: mov    rdi,r13
    0x2c5a1ea: mov    rsi,rax
    0x2c5a1ed: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5a1f2: mov    rdi,r14
    0x2c5a1f5: mov    rsi,r13
    0x2c5a1f8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5a1fd: mov    rdi,r13
    0x2c5a200: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5a205: add    rbx,0x4
    0x2c5a209: cmp    r12,rbx
    0x2c5a20c: jne    2c5a1d0
    0x2c5a20e: add    rsp,0x8
    0x2c5a212: pop    rbx
    0x2c5a213: pop    r12
    0x2c5a215: pop    r13
    0x2c5a217: pop    r14
    0x2c5a219: pop    r15
    0x2c5a21b: pop    rbp
    0x2c5a21c: ret
    0x2c5a21d: mov    rbx,rax
    0x2c5a220: mov    rdi,rsp
    0x2c5a223: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5a228: mov    rdi,rbx
    0x2c5a22b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5a170);
}

// XP2 pending 0x2c5a230
void ResolutionDistrictTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5a230: push   rbp
    0x2c5a231: push   r15
    0x2c5a233: push   r14
    0x2c5a235: push   r13
    0x2c5a237: push   r12
    0x2c5a239: push   rbx
    0x2c5a23a: push   rax
    0x2c5a23b: mov    r14,rdx
    0x2c5a23e: mov    ebp,esi
    0x2c5a240: mov    rbx,rdi
    0x2c5a243: mov    rdi,r14
    0x2c5a246: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5a24b: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c5a250: mov    r15,rax
    0x2c5a253: add    rbx,0x110
    0x2c5a25a: movsxd rsi,ebp
    0x2c5a25d: mov    rdi,rbx
    0x2c5a260: call   1ed4cd0 <Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5a265: mov    rbp,rax
    0x2c5a268: mov    rdi,rbp
    0x2c5a26b: call   1ee5140 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5a270: mov    rbx,rax
    0x2c5a273: mov    rdi,rbp
    0x2c5a276: call   1eed670 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5a27b: mov    r12,rax
    0x2c5a27e: cmp    rbx,r12
    0x2c5a281: je     2c5a2ce
    0x2c5a283: mov    r13,rsp
    0x2c5a286: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5a290: mov    esi,DWORD PTR [rbx]
    0x2c5a292: mov    rdi,r15
    0x2c5a295: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2c5a29a: test   rax,rax
    0x2c5a29d: je     2c5a2c5
    0x2c5a29f: mov    rdi,rax
    0x2c5a2a2: call   1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2c5a2a7: mov    rdi,r13
    0x2c5a2aa: mov    rsi,rax
    0x2c5a2ad: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5a2b2: mov    rdi,r14
    0x2c5a2b5: mov    rsi,r13
    0x2c5a2b8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5a2bd: mov    rdi,r13
    0x2c5a2c0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5a2c5: add    rbx,0x4
    0x2c5a2c9: cmp    r12,rbx
    0x2c5a2cc: jne    2c5a290
    0x2c5a2ce: add    rsp,0x8
    0x2c5a2d2: pop    rbx
    0x2c5a2d3: pop    r12
    0x2c5a2d5: pop    r13
    0x2c5a2d7: pop    r14
    0x2c5a2d9: pop    r15
    0x2c5a2db: pop    rbp
    0x2c5a2dc: ret
    0x2c5a2dd: mov    rbx,rax
    0x2c5a2e0: mov    rdi,rsp
    0x2c5a2e3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5a2e8: mov    rdi,rbx
    0x2c5a2eb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5a230);
}

// XP2 pending 0x2c5a4a0
void ResolutionDistrictTarget::GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c5a4a0: push   r15
    0x2c5a4a2: push   r14
    0x2c5a4a4: push   r13
    0x2c5a4a6: push   r12
    0x2c5a4a8: push   rbx
    0x2c5a4a9: mov    r14,rsi
    0x2c5a4ac: mov    r12,rdi
    0x2c5a4af: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c5a4b4: mov    r15,rax
    0x2c5a4b7: add    r12,0xc
    0x2c5a4bb: mov    rdi,r12
    0x2c5a4be: call   1f401f0 <Types::StaticArray<GameCore::DistrictTypes, 64ul>::size() const@plt>
    0x2c5a4c3: test   eax,eax
    0x2c5a4c5: je     2c5a546
    0x2c5a4c7: xor    ebx,ebx
    0x2c5a4c9: nop    DWORD PTR [rax+0x0]
    0x2c5a4d0: mov    rdi,r12
    0x2c5a4d3: mov    rsi,rbx
    0x2c5a4d6: call   1f242a0 <Types::StaticArray<GameCore::DistrictTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5a4db: cmp    DWORD PTR [rax],0xffffffff
    0x2c5a4de: je     2c5a520
    0x2c5a4e0: mov    rdi,r12
    0x2c5a4e3: mov    rsi,rbx
    0x2c5a4e6: call   1f242a0 <Types::StaticArray<GameCore::DistrictTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5a4eb: mov    esi,DWORD PTR [rax]
    0x2c5a4ed: mov    rdi,r15
    0x2c5a4f0: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2c5a4f5: test   rax,rax
    0x2c5a4f8: je     2c5a520
    0x2c5a4fa: mov    rdi,rax
    0x2c5a4fd: call   1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2c5a502: mov    r13,rax
    0x2c5a505: mov    rdi,r14
    0x2c5a508: mov    rsi,rbx
    0x2c5a50b: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5a510: mov    rdi,rax
    0x2c5a513: mov    rsi,r13
    0x2c5a516: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5a51b: jmp    2c5a533
    0x2c5a51d: nop    DWORD PTR [rax]
    0x2c5a520: mov    rdi,r14
    0x2c5a523: mov    rsi,rbx
    0x2c5a526: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5a52b: mov    rdi,rax
    0x2c5a52e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5a533: add    rbx,0x1
    0x2c5a537: mov    rdi,r12
    0x2c5a53a: call   1f401f0 <Types::StaticArray<GameCore::DistrictTypes, 64ul>::size() const@plt>
    0x2c5a53f: mov    eax,eax
    0x2c5a541: cmp    rbx,rax
    0x2c5a544: jb     2c5a4d0
    0x2c5a546: pop    rbx
    0x2c5a547: pop    r12
    0x2c5a549: pop    r13
    0x2c5a54b: pop    r14
    0x2c5a54d: pop    r15
    0x2c5a54f: ret
    */
    xp2::unimplemented(0x2c5a4a0);
}

// XP2 pending 0x2c5a5c0
Serialization::OStream & ResolutionDistrictTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5a5c0: push   rbp
    0x2c5a5c1: push   r14
    0x2c5a5c3: push   rbx
    0x2c5a5c4: sub    rsp,0x10
    0x2c5a5c8: mov    rbx,rsi
    0x2c5a5cb: mov    r14,rdi
    0x2c5a5ce: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5a5d6: lea    rsi,[rsp+0xc]
    0x2c5a5db: mov    rdi,rbx
    0x2c5a5de: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5a5e3: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5a5e7: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c5a5ec: mov    rdi,rbx
    0x2c5a5ef: mov    esi,ebp
    0x2c5a5f1: mov    rdx,rax
    0x2c5a5f4: call   1f009f0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x2c5a5f9: lea    rsi,[r14+0x110]
    0x2c5a600: mov    rdi,rbx
    0x2c5a603: call   1f70e80 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5a608: lea    rsi,[r14+0xc]
    0x2c5a60c: mov    rdi,rbx
    0x2c5a60f: call   1e3ec80 <Serialization::OStream& Serialization::operator<< <GameCore::DistrictTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::DistrictTypes, 64ul> const&)@plt>
    0x2c5a614: mov    rax,rbx
    0x2c5a617: add    rsp,0x10
    0x2c5a61b: pop    rbx
    0x2c5a61c: pop    r14
    0x2c5a61e: pop    rbp
    0x2c5a61f: ret
    */
    xp2::unimplemented(0x2c5a5c0);
}

// XP2 pending 0x2c5a620
Serialization::IStream & ResolutionDistrictTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5a620: push   r14
    0x2c5a622: push   rbx
    0x2c5a623: sub    rsp,0x18
    0x2c5a627: mov    r14,rsi
    0x2c5a62a: mov    rbx,rdi
    0x2c5a62d: lea    rsi,[rsp+0xc]
    0x2c5a632: mov    rdi,r14
    0x2c5a635: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5a63a: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c5a63f: mov    rdi,r14
    0x2c5a642: mov    rsi,rax
    0x2c5a645: call   1f84e50 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x2c5a64a: mov    DWORD PTR [rbx+0x8],eax
    0x2c5a64d: lea    rsi,[rbx+0x110]
    0x2c5a654: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5a658: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5a660: lea    rcx,[rsp+0x14]
    0x2c5a665: mov    rdi,r14
    0x2c5a668: mov    r8,rsi
    0x2c5a66b: call   1edd810 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5a670: add    rbx,0xc
    0x2c5a674: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5a678: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5a680: lea    rcx,[rsp+0x10]
    0x2c5a685: mov    rdi,r14
    0x2c5a688: mov    rsi,rbx
    0x2c5a68b: mov    r8,rbx
    0x2c5a68e: call   1e79b60 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::DistrictTypes, 64ul>, Types::StaticArray<GameCore::DistrictTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::DistrictTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::DistrictTypes, 64ul>&)@plt>
    0x2c5a693: mov    rax,r14
    0x2c5a696: add    rsp,0x18
    0x2c5a69a: pop    rbx
    0x2c5a69b: pop    r14
    0x2c5a69d: ret
    */
    xp2::unimplemented(0x2c5a620);
}

// XP2 pending 0x2c5f3b0
ResolutionDistrictTarget::ResolutionDistrictTarget() {
    /* XP2 assembly
    0x2c5f3b0: push   rbx
    0x2c5f3b1: mov    rbx,rdi
    0x2c5f3b4: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f3b9: mov    rax,QWORD PTR [rip+0xeaaa98]        # 3b09e58 <vtable for GameCore::Congress::ResolutionDistrictTarget+0x21b50>
    0x2c5f3c0: add    rax,0x10
    0x2c5f3c4: mov    QWORD PTR [rbx],rax
    0x2c5f3c7: add    rbx,0x110
    0x2c5f3ce: mov    rdi,rbx
    0x2c5f3d1: pop    rbx
    0x2c5f3d2: jmp    1e6c990 <Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    xp2::unimplemented(0x2c5f3b0);
}

// XP2 pending 0x2c62f60
ResolutionDistrictTarget::~ResolutionDistrictTarget() {
    /* XP2 assembly
    0x2c62f60: mov    rax,QWORD PTR [rip+0xea6ef1]        # 3b09e58 <vtable for GameCore::Congress::ResolutionDistrictTarget+0x21b50>
    0x2c62f67: add    rax,0x10
    0x2c62f6b: mov    QWORD PTR [rdi],rax
    0x2c62f6e: add    rdi,0x110
    0x2c62f75: jmp    1e07e20 <Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x2c62f60);
}

} // namespace xp2::GameCore::Congress
